"""100% invented, tiny SquashFS4+XZ and ROM container fixtures for CI."""
import io
import lzma
import struct
import zipfile
from firmware_sqfs_recover import REQUIRED,SPRITES,SPRITE_SIZE,recover_from_squash

def dentry(name,ref,kind):
    raw=name.encode('ascii')
    return struct.pack('<IIIHhHH',0,0,1,ref,0,kind,len(raw)-1)+raw

def dir_inode(number,start_offset,length):
    return struct.pack('<HHHHII IIHHI',1,0o755,0,0,0,number,0,2,length,start_offset,0)

def fixture():
    bio=io.BytesIO()
    with zipfile.ZipFile(bio,'w',zipfile.ZIP_DEFLATED) as z:
        for name in REQUIRED:
            if name in SPRITES:
                length=SPRITE_SIZE[SPRITES.index(name)]
                z.writestr(name,bytes(length))
            else:z.writestr(name,b'synthetic-not-rom-data')
    archive=bio.getvalue()
    assert len(archive)<262144
    file_block=lzma.compress(archive,format=lzma.FORMAT_XZ)
    rootdir=dentry('wwe17',32,1)
    wwedir=dentry('games',64,1)
    gamedir=dentry('wwfsstaru7.zip',96,2)
    dirs=rootdir+wwedir+gamedir
    inodes=b''.join((dir_inode(1,0,len(rootdir)),
                     dir_inode(2,len(rootdir),len(wwedir)),
                     dir_inode(3,len(rootdir)+len(wwedir),len(gamedir)),
                     struct.pack('<HHHHII IIII I',2,0o644,0,0,0,4,
                                 96,0xffffffff,0,len(archive),len(file_block))))
    inode_meta=struct.pack('<H',0x8000|len(inodes))+inodes
    dir_meta=struct.pack('<H',0x8000|len(dirs))+dirs
    inode_start=96+len(file_block)
    dir_start=inode_start+len(inode_meta)
    bytes_used=dir_start+len(dir_meta)
    superblock=struct.pack('<5I6H8Q',0x73717368,4,0,262144,0,4,18,0,1,4,0,
        0,bytes_used,bytes_used,0xffffffffffffffff,inode_start,dir_start,bytes_used,bytes_used)
    assert len(superblock)==96
    return superblock+file_block+inode_meta+dir_meta,archive

def run():
    image,archive=fixture()
    raw,report=recover_from_squash(image)
    assert raw==archive
    assert report['rom_crc_verified']==14
    assert len(report['squashfs_block_evidence'])==1
    assert report['squashfs_block_evidence'][0]['xz']
    assert report['source_animation_ownership']=='unmapped'
    try:recover_from_squash(image[:90])
    except ValueError:pass
    else:raise AssertionError('short superblock accepted')
    try:recover_from_squash(b'NOPE'+image[4:])
    except ValueError:pass
    else:raise AssertionError('invalid magic accepted')
    print('CP423_FULL_SQUASHFS_14_MEMBER_SYNTHETIC_RECOVERY_PASS')
if __name__=='__main__':run()
