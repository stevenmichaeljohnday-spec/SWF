#!/usr/bin/env python3
"""Local CP456 read-only runtime diagnosis, never installs packages or modifies ROMs.
Do not conflate compiler availability, ROM correctness, or CI configuration with
an authenticated real-game memory capture.
"""
import argparse
import hashlib
import json
import re
import shutil
import subprocess
from pathlib import Path

EXPECTED_SUPERSTARS_ROM = '93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'


def sha256(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def run(args, timeout=20):
    try:
        result = subprocess.run(args, capture_output=True, text=True, timeout=timeout, check=False)
        return {'exit_code': result.returncode, 'output': (result.stdout + result.stderr).strip()[:5000]}
    except (OSError, subprocess.TimeoutExpired) as error:
        return {'exit_code': None, 'output': str(error)}


def inspect(mame: Path, rom: Path, ghidra: Path | None = None):
    mame = Path(mame)
    rom = Path(rom)
    ghidra = Path(ghidra) if ghidra else None
    report = {'schema': 1, 'checkpoint': 'CP456', 'source_capture_certified': False,
              'sprite_frames_captured': 0, 'runtime': {}}
    compiler = shutil.which('clang')
    report['runtime']['clang'] = {'path': compiler, 'version': run([compiler, '--version'])['output'].splitlines()[0] if compiler else None}
    llvm_config = shutil.which('llvm-config')
    report['runtime']['llvm'] = {'path': llvm_config, 'version': run([llvm_config, '--version'])['output'] if llvm_config else None}
    if mame.is_file():
        ldd = run(['ldd', str(mame)])
        missing = sorted(set(re.findall(r'^\s*([^\s]+)\s+=>\s+not found\s*$', ldd['output'], re.MULTILINE)))
        report['runtime']['mame'] = {'path': str(mame), 'sha256': sha256(mame),
            'missing_libraries': missing, 'linker_exit_code': ldd['exit_code'],
            'loader_usable': ldd['exit_code'] == 0 and not missing,
            'driver_verified': False}
        if report['runtime']['mame']['loader_usable']:
            version = run([str(mame), '-version'])
            xml = run([str(mame), '-listxml', 'wwfsstaru7'])
            report['runtime']['mame']['version'] = version['output'][:200]
            report['runtime']['mame']['driver_verified'] = xml['exit_code'] == 0 and bool(re.search(r'<machine\s+name="wwfsstaru7"', xml['output']))
    else:
        report['runtime']['mame'] = {'path': str(mame), 'present': False, 'loader_usable': False, 'driver_verified': False}
    if rom.is_file():
        actual = sha256(rom)
        report['source_rom'] = {'path': str(rom), 'sha256': actual,
            'matches_cp453_source': actual == EXPECTED_SUPERSTARS_ROM,
            'identity': 'Basic Fun firmware variant; not canonical MAME US revision 7'}
    else:
        report['source_rom'] = {'path': str(rom), 'present': False, 'matches_cp453_source': False}
    java = shutil.which('java')
    version = run([java, '-version']) if java else {'output': ''}
    # Ghidra 12.2 requires JDK 25, not merely a JRE.
    match = re.search(r'(?:openjdk|java)\s+version\s+"?(\d+)', version['output'], re.IGNORECASE)
    if not match:
        match = re.search(r'openjdk\s+(\d+)', version['output'], re.IGNORECASE)
    major = int(match.group(1)) if match else None
    ghidra_exists = bool(ghidra and ghidra.is_file())
    report['runtime']['ghidra'] = {'launcher': str(ghidra) if ghidra else None,
         'launcher_present': ghidra_exists, 'java_major': major,
         'java_25_compatible': bool(major and major >= 25),
         'headless_verified': False}
    if ghidra_exists and major and major >= 25:
        report['runtime']['ghidra']['launcher_executable'] = bool(ghidra.stat().st_mode & 0o111)
    report['capture_ready'] = bool(report['source_rom']['matches_cp453_source'] and
        report['runtime']['mame']['driver_verified'])
    return report


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--mame', type=Path, required=True)
    parser.add_argument('--rom', type=Path, required=True)
    parser.add_argument('--ghidra-headless', type=Path)
    parser.add_argument('--out', type=Path, required=True)
    options = parser.parse_args()
    result = inspect(options.mame, options.rom, options.ghidra_headless)
    options.out.parent.mkdir(parents=True, exist_ok=True)
    if options.out.exists():
        parser.error('refusing to overwrite existing preflight evidence')
    options.out.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps({'mame_loader_usable': result['runtime']['mame']['loader_usable'],
                      'mame_missing_libraries': result['runtime']['mame'].get('missing_libraries', []),
                      'ghidra_java_25_compatible': result['runtime']['ghidra']['java_25_compatible'],
                      'capture_ready': result['capture_ready']}))


if __name__ == '__main__':
    main()
