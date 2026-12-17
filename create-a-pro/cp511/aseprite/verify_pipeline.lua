-- Real Aseprite CLI test. The second frame is an editor fixture, not animation art.
local p = app.params
assert(p.input and p.out, "Missing script params")
local s = app.open(p.input)
assert(s and s.width == 52 and s.height == 94 and s.colorMode == ColorMode.RGB)
assert(#s.frames == 1)
local function file(name) return p.out .. "/" .. name end
local function export(stem)
  app.sprite = s
  app.command.ExportSpriteSheet{
    ui=false, type=SpriteSheetType.HORIZONTAL,
    textureFilename=file(stem .. ".png"),
    dataFilename=file(stem .. ".json"),
    dataFormat=SpriteSheetDataFormat.JSON_ARRAY,
    trim=false, trimSprite=false, mergeDuplicates=false,
    borderPadding=0, shapePadding=0, innerPadding=0,
    listLayers=true, listTags=true
  }
end
s.layers[1].name = "Master"
assert(s:saveAs(file("master.aseprite")))
s:close()
s = assert(app.open(file("master.aseprite")))
assert(#s.frames == 1 and s.layers[1].name == "Master")
assert(s:saveCopyAs(file("roundtrip.png")))
export("master_atlas")
s:newFrame()
s.frames[1].duration = 0.125
s.frames[2].duration = 0.250
local layer = s:newLayer()
layer.name = "Verification only"
local img = Image(1,1,ColorMode.RGB)
img:drawPixel(0,0,app.pixelColor.rgba(12,34,56,255))
s:newCel(layer,2,img,0,0)
s:newTag(1,2).name = "verification"
assert(s:saveAs(file("timeline.aseprite")))
s:close()
s = assert(app.open(file("timeline.aseprite")))
assert(#s.frames == 2 and #s.layers == 2 and #s.tags == 1)
assert(s.layers[1].name == "Master" and s.layers[2].name == "Verification only")
assert(s.tags[1].name == "verification")
assert(math.abs(s.frames[1].duration-0.125)<0.0001)
assert(math.abs(s.frames[2].duration-0.250)<0.0001)
assert(s.layers[2]:cel(1)==nil and s.layers[2]:cel(2)~=nil)
export("timeline_atlas")
print("SWF_ASEPRITE_EDITABLE_TIMELINE_COMPLETE")
