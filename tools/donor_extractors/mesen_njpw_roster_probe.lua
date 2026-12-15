-- Mesen 2 / Shin Nihon Pro Wrestling (1993) native game-frame capture.
-- Uses Mesen's built-in Lua API to bypass GUI export and keyboard binding.
-- The game runs unmodified; no animation, movement or engine data is imported.
-- Config prerequisite: Debug.ScriptWindow.AllowIoOsAccess=true.
local frame = 0
local folder = emu.getScriptDataFolder()
if folder == "" then
  emu.log("Enable Debug > Script Window > Allow access to I/O and OS functions")
else
  emu.log("Capturing to " .. folder)
end
local function buttonDuring(a, b)
  return frame >= a and frame < b
end
emu.addEventCallback(function()
  frame = frame + 1
  -- Diagnostic: observe title -> selection -> entrance -> ring progression.
  if folder ~= "" and frame > 1700 and frame < 3100 and frame % 35 == 0 then
    local path = folder .. "/frame_" .. string.format("%04d",frame) .. ".png"
    local handle = io.open(path,"wb")
    if handle then
      handle:write(emu.takeScreenshot())
      handle:close()
    end
  end
end, emu.eventType.endFrame)
emu.addEventCallback(function()
  emu.setInput({
    start=buttonDuring(1910,1930) or buttonDuring(2020,2035) or buttonDuring(2290,2310),
    right=buttonDuring(2100,2110) or buttonDuring(2160,2170) or buttonDuring(2220,2230),
    a=buttonDuring(2360,2380)
  },0)
end, emu.eventType.inputPolled)
