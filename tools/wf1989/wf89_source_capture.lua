-- CP429 consecutive Superstars source RAM reference capture.
-- Offline MAME only; NEVER linked into Super WrestleFest native gameplay.
local m=manager.machine
local sprite=assert(m.memory.shares[':spriteram'])
local palette=assert(m.memory.shares[':palette'])
local space=assert(m.devices[':maincpu'].spaces['program'])
local out=assert(os.getenv('SWF_CAPTURE_DIR'))
local first=tonumber(os.getenv('SWF_FIRST') or '-1')
local second=tonumber(os.getenv('SWF_SECOND') or '-1')
local period=tonumber(os.getenv('SWF_CAPTURE_PERIOD') or '1')
local begin_frame=tonumber(os.getenv('SWF_CAPTURE_START') or '335')
local end_frame=tonumber(os.getenv('SWF_CAPTURE_END') or '610')
local screenshot_period=tonumber(os.getenv('SWF_SCREENSHOT_PERIOD') or '30')
if first<-1 or first>7 or second<-1 or second>7 then error('invalid selection') end
if period<1 or period>10000 or period%1~=0 then error('invalid capture period') end
if begin_frame<1 or begin_frame%1~=0 or end_frame<begin_frame or end_frame%1~=0 then
 error('invalid capture frame boundaries') end
if screenshot_period<0 or screenshot_period%1~=0 then error('invalid screenshot interval') end
local coin=assert(m.ioport.ports[':SYSTEM'].fields['Coin 1'])
local start=assert(m.ioport.ports[':P1'].fields['Button A (1P VS CPU - Power Up)'])
local button=assert(m.ioport.ports[':P1'].fields['P1 Button 1'])
local n=0
local function dump(share,path,length)
 local f=assert(io.open(path,'wb'))
 for x=0,length-2,2 do f:write(string.pack('>I2',share:read_u16(x))) end
 assert(f:close())
end
emu.register_frame_done(function()
 n=n+1
 if n==115 then coin:set_value(1) end
 if n==121 then coin:set_value(0) end
 if n==155 then start:set_value(1) end
 if n==163 then start:set_value(0) end
 if n==215 or n==310 then button:set_value(1) end
 if n==225 or n==319 then button:set_value(0) end
 -- Source-reference memory edit only; ROM is NEVER modified.
 if n>=335 and n<=610 then
  if first>=0 then space:write_u8(0x1c0071,first) end
  if second>=0 then space:write_u8(0x1c006f,second) end
 end
 if n>=begin_frame and n<=end_frame and (n-begin_frame)%period==0 then
  local tag=string.format('%06d',n)
  dump(sprite,out..'/frame_'..tag..'_sprite.bin',0x400)
  dump(palette,out..'/frame_'..tag..'_palette.bin',0x300)
  if screenshot_period>0 and (n-begin_frame)%screenshot_period==0 then
   m.video:snapshot() -- MAME chooses filename: screenshot not actor proof
  end
  print('SWF_CP429_SOURCE_RAM_FRAME',n)
 end
end,'swf-cp429-source-sequence')
