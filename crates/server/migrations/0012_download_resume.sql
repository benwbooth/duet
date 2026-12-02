-- What a direct download needs to start again after a restart.
ALTER TABLE downloads ADD COLUMN url TEXT;
ALTER TABLE downloads ADD COLUMN filename TEXT;
ALTER TABLE downloads ADD COLUMN author TEXT;
