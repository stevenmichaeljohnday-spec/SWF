-- CP11: drive the original 1993 New Japan ROM to Big Van Vader in-ring.
-- Verified against Mesen 2.1.1. The sequence starts at a fresh ROM boot.
-- Mesen 'Debug > Sprite Viewer' (Ctrl+3) provides an isolated native body.
-- This script only injects controller input and pauses on Vader's standing pose.
local frame = 0
local function press(a,b) return frame >= a and frame < b end
emu.addEventCallback(function()
  frame = frame + 1
  if frame == 3600 then
    emu.log("Big Van Vader vs Jushin Thunder Liger: in-ring frame ready")
    emu.breakExecution()
  end
end, emu.eventType.endFrame)
emu.addEventCallback(function()
  emu.setInput({
    start = press(1910,1930) or press(2020,2035) or press(2290,2310) or
            press(3100,3112) or press(3430,3443),
    right = press(2420,2430) or press(2470,2480) or
            press(2520,2530) or press(2570,2580),
    a = press(2700,2712) or press(2800,2812) or
        press(2960,2972) or press(3250,3262)
  },0)
end, emu.eventType.inputPolled)
