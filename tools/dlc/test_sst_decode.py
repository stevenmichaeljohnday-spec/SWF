"""Synthetic decoder regression: exact RGBA4444, high-bit wrap, rejects corruption."""
import pathlib, struct, subprocess, tempfile, sys
decoder=sys.argv[1]
with tempfile.TemporaryDirectory() as td:
    root=pathlib.Path(td)
    source=root/'source.sst'; output=root/'out.pam'
    palette=[0]*128
    palette[1]=0xf00f  # red
    palette[2]=0x0f0f  # green
    palette[3]=0x00ff  # blue
    binary=(bytes.fromhex('0074737301006d4b') +
            struct.pack('<IIHH',2,2,0x43,0) +
            struct.pack('<128H',*palette) + bytes([1,2,3,128]))
    assert len(binary)==280
    source.write_bytes(binary)
    subprocess.run([decoder,str(source),str(output)],check=True)
    contents=output.read_bytes()
    header, pixels=contents.split(b'ENDHDR\n',1)
    assert b'WIDTH 2\nHEIGHT 2' in header
    assert pixels==bytes.fromhex('ff0000ff 00ff00ff 0000ffff 00000000'),pixels.hex()
    alt=binary[:6]+bytes.fromhex('6800')+binary[8:]
    source.write_bytes(alt)
    subprocess.run([decoder,str(source),str(output)],check=True)
    assert output.read_bytes().split(b'ENDHDR'+bytes([10]),1)[1]==pixels
    source.write_bytes(binary[:-1])
    assert subprocess.run([decoder,str(source),str(output)],capture_output=True).returncode!=0
    source.write_bytes(binary[:16]+bytes([0xff,0xff])+binary[18:])
    assert subprocess.run([decoder,str(source),str(output)],capture_output=True).returncode!=0
print('PASS synthetic RGBA4444, palette repeat and corrupt-file rejection')
