#!/usr/bin/env python3
"""Reassemble the user's existing CP482 source-master archive from Drive segments.
Read-only input; verify each exact SHA256 and the final archive before returning success.
"""
import argparse, hashlib, json, zipfile
from pathlib import Path

def restore(parts_dir:Path, manifest_path:Path, output:Path)->None:
    meta=json.loads(manifest_path.read_text())
    if not isinstance(meta.get('parts'),list) or not meta['parts']:
        raise ValueError('missing source master segment manifest')
    output=output.resolve()
    if output.exists():raise FileExistsError('Refusing to overwrite existing archive: '+str(output))
    full=hashlib.sha256()
    try:
        with output.open('xb') as dest:
            for i,part in enumerate(meta['parts'],1):
                expected_name=part['name']
                path=parts_dir/expected_name
                if not path.is_file():
                    # Original local parts omit the explicit _of_04 label in Drive.
                    path=parts_dir/expected_name.replace(f'_{i:02d}.part',f'_{i:02d}_of_{len(meta["parts"]):02d}.part')
                if not path.is_file():raise FileNotFoundError(expected_name)
                piece=hashlib.sha256();size=0
                with path.open('rb') as source:
                    while data:=source.read(1024*1024):
                        dest.write(data);size+=len(data);piece.update(data);full.update(data)
                if size!=part['size'] or piece.hexdigest()!=part['sha256']:
                    raise ValueError('Segment does not match manifest: '+str(path))
        if full.hexdigest()!=meta['archive_sha256']:
            raise ValueError('Reconstructed archive SHA256 mismatch')
        with zipfile.ZipFile(output) as z:
            if z.testzip():raise ValueError('Reconstructed ZIP CRC mismatch')
            if 'CP482/private/data.win' not in z.namelist():
                raise ValueError('Resource database missing from ZIP')
    except BaseException:
        output.unlink(missing_ok=True)
        raise
    print('SWF_CP482_SOURCE_MASTER_RESTORED',output,full.hexdigest())

def main():
    ap=argparse.ArgumentParser(description='Restore and verify CP482 source master from Google Drive parts')
    ap.add_argument('--parts-dir',type=Path,required=True)
    ap.add_argument('--manifest',type=Path,required=True)
    ap.add_argument('--output',type=Path,required=True)
    args=ap.parse_args();restore(args.parts_dir,args.manifest,args.output)
if __name__=='__main__':main()
