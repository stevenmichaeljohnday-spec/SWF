"""Tests real Lua code using a mock MAME host, NOT authentic game capture."""
import ctypes,ctypes.util,json,sys,tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'src'))
from cp455_validate_capture import validate
lib=ctypes.CDLL(ctypes.util.find_library('lua5.4') or 'liblua5.4.so.0')
lib.luaL_newstate.restype=ctypes.c_void_p
lib.luaL_openlibs.argtypes=[ctypes.c_void_p]
lib.luaL_loadfilex.argtypes=[ctypes.c_void_p,ctypes.c_char_p,ctypes.c_char_p]
lib.luaL_loadfilex.restype=ctypes.c_int
lib.lua_pcallk.argtypes=[ctypes.c_void_p,ctypes.c_int,ctypes.c_int,ctypes.c_int,ctypes.c_longlong,ctypes.c_void_p]
lib.lua_pcallk.restype=ctypes.c_int
lib.luaL_loadstring.argtypes=[ctypes.c_void_p,ctypes.c_char_p]
lib.luaL_loadstring.restype=ctypes.c_int
lib.lua_tolstring.argtypes=[ctypes.c_void_p,ctypes.c_int,ctypes.c_void_p]
lib.lua_tolstring.restype=ctypes.c_char_p
lib.lua_close.argtypes=[ctypes.c_void_p]
def call(L,src):
 rc=lib.luaL_loadstring(L,src.encode())
 if rc==0:rc=lib.lua_pcallk(L,0,0,0,0,None)
 if rc:raise AssertionError((lib.lua_tolstring(L,-1,None) or b'Lua failed').decode())
def test():
 with tempfile.TemporaryDirectory() as tmp:
  L=lib.luaL_newstate();assert L;lib.luaL_openlibs(L)
  try:
   # Real Lua runtime, strictly synthetic mocked MAME device for contract testing.
   call(L,"""
local cpu = { spaces = {program = { read_u8 = function(self, addr)
 return (addr + _tick) % 256 end } } }
_tick=0
manager={machine={system={name='wwfsstaru7'}, devices={[':maincpu']=cpu},
 time={as_double=function(self) return 1+_tick/60 end},
 memory={shares={[':palette']={size=768,read_u16=function(self,o)
 return ((o+_tick)*257) % 65536 end}}}}}
emu={register_frame_done=function(fn) _capture_frame=fn end,
 print_info=function(m) end}
local orig=os.getenv
os.getenv=function(k)
 if k=='SWF_CAPTURE_DIR' then return '"""+tmp+"""' end
 if k=='SWF_CAPTURE_FRAMES' then return '3' end
 return orig(k) end
""")
   path=Path(__file__).resolve().parents[1]/'src/cp455_mame_capture.lua'
   assert lib.luaL_loadfilex(L,str(path).encode(),None)==0
   assert lib.lua_pcallk(L,0,0,0,0,None)==0,(lib.lua_tolstring(L,-1,None) or b'').decode()
   call(L,'for i=0,2 do _tick=i;_capture_frame() end')
  finally:lib.lua_close(L)
  audit=validate(tmp,expected_frames=3)
  assert audit['total_frames']==3
  assert audit['frames'][0]['sprite_sha256']!=audit['frames'][1]['sprite_sha256']
  assert audit['frames'][1]['palette_sha256']!=audit['frames'][2]['palette_sha256']
  assert not audit['rom_identity_verified']
 print('CP455 Lua engine contract PASS: 3 synthetic MAME mock frames, real Lua 5.4 interpreter, 1024+768 bytes each')
if __name__=='__main__':test()
