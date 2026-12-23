-- Original 1993 All Japan SNES sprite-memory capture (Mesen 2.1.1).
-- Run the original ROM unchanged with this Lua script. Controller port 1 MUST be SnesController.
-- Set SNES AJPW_SELECT_NAV=none|up|down|left|right by editing NAV below.
local NAV="none"
local frame=0
local folder=emu.getScriptDataFolder()
if folder=="" then error("Enable Mesen Script Window > Allow I/O and OS access") end
local target={[180]=true,[360]=true,[550]=true,[750]=true,[950]=true,
 [1200]=true,[1300]=true,[1450]=true,[1600]=true,[1800]=true}
local function save(name,data)
  local f=assert(io.open(folder.."/"..name,"wb"))
  f:write(data);f:close()
end
local function readmem(t,n)
  local out={}
  for i=0,n-1 do out[#out+1]=string.char(emu.read(i,t)) end
  return table.concat(out)
end
local function dump(n)
  save("frame_"..n..".png",emu.takeScreenshot())
  save("oam_"..n..".bin",readmem(emu.memType.snesSpriteRam,544))
  save("vram_"..n..".bin",readmem(emu.memType.snesVideoRam,65536))
  save("cgram_"..n..".bin",readmem(emu.memType.snesCgRam,512))
  local state=emu.getState()
  local ppu=state["ppu"]
  if type(ppu)=="table" then
    local addr=ppu["oamBaseAddress"]
    local mode=ppu["oamMode"]
    save("ppu_"..n..".txt",
      "oamBaseAddress_words="..tostring(addr).."\n"
      .."oamMode="..tostring(mode).."\n"
      .."OBJ_base_bytes="..(type(addr)=="number" and tostring(addr*2) or "unknown").."\n"
      .."name_table_offset_requires_independent_verification=true\n")
  end
end
emu.addEventCallback(function()
  frame=frame+1
  if target[frame] then dump(frame) end
end,emu.eventType.endFrame)
emu.addEventCallback(function()
  local function pulse(a,b) return frame>=a and frame<b end
  local nav=pulse(965,982)
  emu.setInput({
    start=pulse(270,287) or pulse(465,484) or pulse(660,677)
          or pulse(820,837) or pulse(1040,1055),
    a=pulse(520,540) or pulse(710,725) or pulse(875,890),
    b=pulse(925,940),
    up=nav and NAV=="up",down=(nav and NAV=="down") or pulse(600,609),
    left=nav and NAV=="left",right=nav and NAV=="right"
  },0)
end,emu.eventType.inputPolled)
