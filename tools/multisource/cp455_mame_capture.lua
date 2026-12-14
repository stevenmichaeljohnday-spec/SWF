-- CP455: read-only WWF Superstars per-frame emulated RAM capture.
-- MAME -autoboot_script path/to/cp455_mame_capture.lua
-- Environment: SWF_CAPTURE_DIR=/absolute/private/empty/dir, SWF_CAPTURE_FRAMES=180
-- Does NOT automate character selection, certify animation identities, or edit ROM/RAM.
local machine = manager.machine
assert(machine and machine.system and machine.system.name == 'wwfsstaru7', 'CP455 requires wwfsstaru7 driver')
local cpu = assert(machine.devices[':maincpu'], 'main CPU unavailable')
local space = assert(cpu.spaces['program'], 'main CPU program address space unavailable')
-- Palette mapped write-only on M68000 bus: direct CPU reads could return
-- open-bus values. Read the backing MAME palette memory share instead.
local palette_share = assert(machine.memory and machine.memory.shares[':palette'], 'backing :palette memory share unavailable')
-- MAME 0.242 declares a 0x1000-byte backing palette share. The game uses
-- its first 384 x 16-bit colour words for the source renderer. Accept the
-- earlier 0x300-byte fixture but do not reject a correctly sized share.
assert(palette_share.size == 4096 or palette_share.size == 768, 'unsupported palette share size')
local dir = assert(os.getenv('SWF_CAPTURE_DIR'), 'SWF_CAPTURE_DIR must be supplied')
assert(dir:sub(1,1) == '/' and not dir:find('[\r\n]') and not dir:find('%.%.'), 'unsafe capture dir')
local total = tonumber(os.getenv('SWF_CAPTURE_FRAMES') or '180')
assert(total and total >= 1 and total <= 3600 and total == math.floor(total), 'bad capture frame limit')
local skip = tonumber(os.getenv('SWF_CAPTURE_SKIP_FRAMES') or '0')
assert(skip and skip >= 0 and skip <= 360000 and skip == math.floor(skip), 'bad frame skip')
-- Require a new empty folder; no existing capture files may be overwritten.
assert(not io.open(dir .. '/manifest.ndjson','rb'), 'capture manifest already exists')
for i=0,total-1 do
 for _,kind in ipairs({'sprite','palette'}) do
  local existing=io.open(dir .. '/' .. string.format('%s_%06d.bin',kind,i),'rb')
  if existing then existing:close();error('capture frame already exists; refusing overwrite') end
 end
end
local file = assert(io.open(dir .. '/manifest.ndjson','wb'), 'capture directory must exist, be empty and writable')
file:write('{"schema":1,"type":"header","driver":"wwfsstaru7","capture_tool":"cp455_mame_capture.lua","clock":"emulated_time_us","sprite_address":"0x100000","sprite_bytes":1024,"palette_address":"0x140000","palette_bytes":768,"screen_flipped":null,"source_identity":"runtime_needs_rom_sha_verification"}\n')
file:flush()
local count = 0
local skipped = 0
local stopped = false
local function sample()
 if stopped then return end
 if skipped < skip then skipped = skipped + 1; return end
 local stamp = math.floor(machine.time:as_double() * 1000000 + 0.5)
 -- Read emulated *logical* CPU addresses, not host memory or tile atlas.
 local sprite, palette = {}, {}
 for i=0,1023 do sprite[i+1] = string.char(space:read_u8(0x100000+i)) end
 for i=0,383 do
  local word = palette_share:read_u16(2*i)
  assert(word >= 0 and word <= 65535, 'bad palette share word')
  palette[2*i+1] = string.char(math.floor(word/256))
  palette[2*i+2] = string.char(word%256)
 end
 local sn = string.format('sprite_%06d.bin', count)
 local pn = string.format('palette_%06d.bin', count)
 local sf = assert(io.open(dir .. '/' .. sn, 'wb'), 'could not create sprite RAM sample')
 assert(sf:write(table.concat(sprite)));assert(sf:close())
 local pf = assert(io.open(dir .. '/' .. pn, 'wb'), 'could not create palette RAM sample')
 assert(pf:write(table.concat(palette)));assert(pf:close())
 -- Do NOT fabricate screen flipping, wrestler identity or gameplay phase.
 assert(file:write(string.format('{"type":"frame","index":%d,"emulated_us":%d,"sprite_file":"%s","palette_file":"%s"}\n', count, stamp, sn, pn)))
 file:flush()
 count=count+1
 if count == total then
  assert(file:write(string.format('{"type":"footer","total_frames":%d}\n',count)))
  file:flush();assert(file:close());stopped=true
  emu.print_info('CP455 read-only capture complete: ' .. count .. ' frames in ' .. dir)
 end
end
emu.register_frame_done(sample)
emu.print_info('CP455 read-only RAM capture enabled for ' .. total .. ' frames after skipping ' .. skip .. ' frames')
