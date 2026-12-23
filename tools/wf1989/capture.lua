-- MAME autoboot script. Addresses require reviewed driver map.
local cpu=assert(manager.machine.devices[':maincpu'])
local space=assert(cpu.spaces['program'])
local start=assert(tonumber(os.getenv('SWF_SPRITE_BASE')), 'SWF_SPRITE_BASE required')
local palette=assert(tonumber(os.getenv('SWF_PALETTE_BASE')), 'SWF_PALETTE_BASE required')
local out=assert(os.getenv('SWF_CAPTURE_DIR'))
local frame=0
local function dump(path,base,n)
 local f=assert(io.open(path,'wb'))
 for i=0,n-1,2 do f:write(string.pack('>I2',space:read_u16(base+i))) end
 f:close()
end
emu.register_frame_done(function()
 frame=frame+1
 if frame%60==0 then
  local prefix=out..'/frame_'..string.format('%06d',frame)
  dump(prefix..'_sprite.bin',start,0x400)
  dump(prefix..'_palette.bin',palette,0x300)
 end
end,'frame')
