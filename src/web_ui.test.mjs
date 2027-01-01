// Chromium acceptance for the actual BenLang HTTP session adapter. The server
// must use an isolated database; BenLang owns session and dispatch regressions.
import test from 'node:test';
import assert from 'node:assert/strict';
import {createRequire} from 'node:module';
const require=createRequire(import.meta.url);
const {chromium}=require(process.env.PLAYWRIGHT_MODULE||'playwright');
const url=process.env.DUET_TEST_URL;
if(!url)throw new Error('DUET_TEST_URL must identify an isolated Duet server');

test('shared Duet browser views use real sessions input and scrolling',async()=>{
  const browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM,args:['--no-sandbox']});
  try{
    const first=await browser.newContext({viewport:{width:1160,height:760}});
    const second=await browser.newContext({viewport:{width:1160,height:760}});
    const page=await first.newPage(),other=await second.newPage();
    await page.addInitScript(()=>{const AudioClass=window.Audio;window.Audio=class extends AudioClass{constructor(...args){super(...args);window.duetAcceptanceMedia=this;}};});
    const errors=[];page.on('pageerror',error=>errors.push(error.message));
    await page.goto(url);await other.goto(url);
    await page.locator('[data-action="nav:settings"]').first().waitFor();
    await other.locator('[data-action="nav:settings"]').first().waitFor();
    const sibling=await first.newPage();await sibling.goto(url);
    await sibling.locator('[data-action="nav:settings"]').first().waitFor();
    const act=async action=>{
      await Promise.all([page.waitForResponse(r=>r.url().endsWith('/benui/event')&&r.request().postDataJSON().action===action),page.locator(`[data-action="${action}"]`).first().click()]);
      await page.waitForTimeout(80);
      assert.equal(await page.locator('#status').textContent(),'');
    };
    await page.screenshot({path:'/tmp/duet-live-library.png'});
    assert.equal(await page.evaluate(()=>document.fonts.check('700 32px "DejaVu Serif"')),true);
    await act('drawer:fold_jobs');
    await act('drawer:fold_jobs');
    await act('drawer:jobs');
    await act('drawer:downloads');
    assert.equal(await page.locator('[data-action="drawer:fold_downloads"]').count(),0);
    await act('sidebar:toggle');
    await page.waitForFunction(()=>document.querySelector('[data-action="nav:settings"]')===null);
    await act('sidebar:toggle');
    await page.locator('[data-action="nav:settings"]').first().waitFor();
    for(const view of ['discover','podcasts','briefing','jobs','settings']){
      await act(`nav:${view}`);
      await page.screenshot({path:`/tmp/duet-live-${view}.png`});
    }
    assert.equal(await other.getByText('Library',{exact:true}).count(),2,'separate browser remains in Library');
    assert.equal(await sibling.getByText('Library',{exact:true}).count(),2,'another tab in the same browser keeps its own state');
    const scroll=page.locator('[data-scroll-offset]');
    await scroll.hover();await page.mouse.wheel(0,380);
    await page.waitForFunction(()=>Number(document.querySelector('[data-scroll-offset]').dataset.scrollOffset)>0);
    const down=Number(await scroll.getAttribute('data-scroll-offset'));
    assert.ok(down>0);
    await page.screenshot({path:'/tmp/duet-live-settings-scrolled.png'});
    await page.mouse.wheel(0,-1000);
    await page.waitForFunction(()=>Number(document.querySelector('[data-scroll-offset]').dataset.scrollOffset)===0);
    await act('nav:library');
    const input=page.locator('[data-action="focus:lib_search"] input');
    const initialBooks=await page.locator('[data-action^="work:"]').count();
    await input.fill('Pride');
    await page.waitForFunction(count=>document.querySelectorAll('[data-action^="work:"]').length<count,initialBooks);
    await input.fill('');
    await page.waitForFunction(count=>document.querySelectorAll('[data-action^="work:"]').length===count,initialBooks);
    await act('work:1');await page.screenshot({path:'/tmp/duet-live-work.png'});
    await act('read:1');await page.screenshot({path:'/tmp/duet-live-reader.png'});
    await page.waitForURL('**/#/read/1/read-audiobook');
    await page.goBack();
    await page.locator('[data-action="read:1"]').first().waitFor();
    assert.equal(new URL(page.url()).hash,'#/work/1');
    await page.goForward();
    await page.locator('[data-action="menu:chapters"]').first().waitFor();
    await page.goto(url+'/#/read/1/listen-cast');
    await page.getByText('Switch to Read Along',{exact:true}).first().waitFor();
    await act('reader:cycle_mode');
    await page.waitForURL('**/#/read/1/read-cast');
    await act('reader:cycle_mode');
    await page.waitForURL('**/#/read/1/listen-cast');
    await page.goto(url+'/#/read/1/read-audiobook');
    await page.reload();
    await page.locator('[data-action="menu:chapters"]').first().waitFor();
    const frames=[];
    page.on('response',r=>{
      if(r.url().endsWith('/benui/event')&&r.request().postDataJSON().kind==='frame')frames.push(performance.now());
    });
    await act("menu:chapters");
    await act("chapter:1");
    await page.waitForTimeout(500);
    assert.ok(frames.length>0&&frames.length<25,'frame transport follows the bounded native animation');
    const finished=frames.length;
    await page.waitForTimeout(240);
    assert.equal(frames.length,finished,'settled reader stops requesting frames');
    await act('menu:display');
    await page.keyboard.press('Escape');
    await page.waitForTimeout(100);
    await act('nav:settings');
    const voiceSwitch=page.locator('[data-action="voices:auto"]').first();
    await voiceSwitch.waitFor();
    await act('voices:install');
    await page.locator('[data-action="voices:confirm"]').first().waitFor();
    await act('voices:cancel');
    assert.equal(await page.locator('[data-action="voices:confirm"]').count(),0);
    await act('voices:idle');
    await page.getByText(/After 10 minutes/).first().waitFor();
    await act('voices:auto');
    await page.waitForFunction(()=>document.querySelector('[data-action="voices:auto"]').getAttribute('aria-checked')==='true');
    await act('voices:auto');
    await page.waitForFunction(()=>document.querySelector('[data-action="voices:auto"]').getAttribute('aria-checked')==='false');
    await act('voices:status');
    await page.locator('[data-action="voices:install"]').first().waitFor();
    await page.screenshot({path:'/tmp/duet-live-voices.png'});
    await act('nav:setup');await page.screenshot({path:'/tmp/duet-live-setup.png'});
    const denied=await page.evaluate(async()=>{
      const response=await fetch('/benui/event',{method:'POST',headers:{'Content-Type':'application/json','X-Benui-Request':'1'},body:JSON.stringify({kind:'action',id:0,action:'window:close'})});return response.status;
    });
    assert.equal(denied,403);
    if(process.env.DUET_MEDIA_WORK_ID){
      await act('nav:podcasts');
      await scroll.hover();await page.mouse.wheel(0,1200);
      await page.waitForFunction(()=>Number(document.querySelector("[data-scroll-offset]").dataset.scrollOffset)>0);
      await page.locator('[data-action="ep:play:3"]').last().click();
      await page.waitForFunction(()=>window.duetAcceptanceMedia.currentTime>1&&!window.duetAcceptanceMedia.paused);
      await page.locator('[data-action="ep:play:3"]').last().click();
      await page.waitForFunction(()=>window.duetAcceptanceMedia.paused);
      await act('nav:library');
      const work=process.env.DUET_MEDIA_WORK_ID;
      await page.locator('[data-action="focus:lib_search"] input').fill('Browser playback diagnostic');
      await page.waitForTimeout(100);
      await act(`work:${work}`);await act(`read:${work}`);await act('player:back15');await act('player:toggle');
      await page.waitForFunction(()=>window.duetAcceptanceMedia.currentTime>1);
      const playback=await page.evaluate(()=>({paused:window.duetAcceptanceMedia.paused,time:window.duetAcceptanceMedia.currentTime,duration:window.duetAcceptanceMedia.duration,ended:window.duetAcceptanceMedia.ended,error:window.duetAcceptanceMedia.error?.code,status:document.querySelector('#status').textContent}));
      assert.equal(playback.paused,false,JSON.stringify(playback));
      await act('player:toggle');
      assert.equal(await page.evaluate(()=>window.duetAcceptanceMedia.paused),true);
    }
    assert.deepEqual(errors,[]);
    await first.close();await second.close();
  }finally{await browser.close();}
});
