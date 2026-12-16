-- Super WrestleFest: immutable master import/export smoke test.
-- Aseprite v1.3.x Lua API, based on official bundled Aseprite CLI tests.
-- Run: aseprite -b -script import_export.lua --script-param input=/abs/path.png ...
local p = app.params
assert(p.input and p.project and p.sheet and p.data and p.roundtrip, 'Missing script params')
local sprite = app.open(p.input)
assert(sprite, 'Could not open the approved master')
assert(sprite.width == 52 and sprite.height == 94, 'Approved master geometry changed')
assert(sprite.colorMode == ColorMode.RGB, 'Approved master must remain RGBA/RGB colour mode')
assert(sprite:saveAs(p.project), 'Could not save Aseprite editable project')
assert(sprite:saveAs(p.roundtrip), 'Could not save PNG roundtrip')
app.sprite = sprite
app.command.ExportSpriteSheet{
  type=SpriteSheetType.HORIZONTAL,
  textureFilename=p.sheet,
  dataFilename=p.data,
  trim=false,
  mergeDuplicates=false
}
print('SWF_ASEPRITE_SMOKE_COMPLETE')
