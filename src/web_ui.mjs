import {UiTreeRenderer} from '/benui/runtime/uiel.mjs';

const host=document.getElementById('duet'),status=document.getElementById('status');
const media=new Audio();
let ready=false,queue=Promise.resolve(),mediaRevision=-1,session='';
const report=error=>{status.textContent=error.message||String(error);};
async function request(path,data){
  const response=await fetch(path,{method:'POST',credentials:'same-origin',headers:{'Content-Type':'application/json','X-Benui-Request':'1','X-Benui-Session':session},body:JSON.stringify(data)});
  const value=await response.json();
  if(!response.ok)throw new Error(value.error||'Duet could not complete the request.');
  if(value.session)session=value.session;
  return value;
}
const renderer=new UiTreeRenderer(host,{name:'Duet',resolveImage:source=>source.startsWith('/benui/r/')?source:source.startsWith('image://icon/')?'/benui/icon/'+encodeURIComponent(source.slice(13)):null,onEvent:event=>{
  if(!ready)return;
  // Text editing is owned by the browser input; only meaningful UI events
  // cross the session transport, never generic keystrokes or private content.
  if(event.kind==='key'){
    if(event.phase!=='keydown')return;
    const editing=['textfield','textarea','combobox'].includes(renderer.nodes.get(event.id)?.wire.kind);
    if(editing&&!['Enter','Escape'].includes(event.key))return;
    if(!['Escape','Enter','ArrowUp','ArrowDown','PageUp','PageDown','ArrowLeft','ArrowRight',' ','1','2','3','4','5','6','7','[',']','+','=','-','d','c','a','/'].includes(event.key))return;
  }
  queue=queue.then(()=>request('/benui/event',event)).then(update).catch(report);
}});
let nextFrame=0,activeRoute;
async function update(value){
  clearTimeout(nextFrame);
  if(value.route!==activeRoute){
    const method=activeRoute===undefined?'replaceState':'pushState';
    activeRoute=value.route;
    if(location.hash!=='#'+activeRoute)history[method](null,'','#'+activeRoute);
  }
  renderer.update(value.scene);
  // Pure transport. The shared scene requests redraws only during animation.
  if(value.nextFrameMs>0){
    nextFrame=setTimeout(()=>{
      if(ready)queue=queue.then(()=>ready?request('/benui/event',{kind:'frame'}):null)
        .then(frame=>frame&&update(frame)).catch(report);
    },Math.max(16,value.nextFrameMs));
  }
  const effect=value.media;
  if(effect.revision!==mediaRevision){
    mediaRevision=effect.revision;
    media.playbackRate=effect.rate/100;
    const source=effect.source?new URL(effect.source,location.href).href:'';
    if(source&&media.src!==source)media.src=source;
    if(source&&Math.abs(media.currentTime-effect.position)>.25)media.currentTime=effect.position;
    if(effect.playing){
      if(!source)throw new Error('This item has no playable audio file.');
      await media.play();
    }else media.pause();
  }
}
media.addEventListener('error',()=>report(new Error('The browser could not play this audio file.')));
let previousSecond=-1;
function mediaPosition(ended=false){
  const second=Math.floor(media.currentTime);
  if(!ready||!media.src||(!ended&&second===previousSecond))return;
  previousSecond=second;
  queue=queue.then(()=>request('/benui/event',{kind:'media',revision:mediaRevision,position:second,ended})).then(update).catch(report);
}
media.addEventListener('timeupdate',()=>mediaPosition());
media.addEventListener('ended',()=>mediaPosition(true));
try{
  await Promise.all(['14px Inter','400 18px "DejaVu Serif"','700 32px "DejaVu Serif"'].map(font=>document.fonts.load(font)));
  const route=location.hash.startsWith('#/')?location.hash.slice(1):location.pathname;
  await update(await request('/benui/session',{route}));
  ready=true;
  await update(await request('/benui/event',{kind:'resize',width:Math.max(320,innerWidth),height:Math.max(240,innerHeight)}));
}catch(error){report(error);}
addEventListener('hashchange',()=>{
  if(!ready)return;
  const route=location.hash.slice(1)||'/';
  queue=queue.then(()=>request('/benui/event',{kind:'navigate',route})).then(update).catch(report);
});
addEventListener('pagehide',()=>{ready=false;media.pause();renderer.dispose();if(session)fetch('/benui/close',{method:'POST',credentials:'same-origin',keepalive:true,headers:{'X-Benui-Request':'1','X-Benui-Session':session}}).catch(()=>{});});
