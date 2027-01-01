"""Package the Windows x64 and Android ARM64 builds of Russian GD."""
import argparse
import json
import os
from pathlib import Path
import struct
from tempfile import NamedTemporaryFile
from zipfile import ZipFile, ZIP_DEFLATED


def check_library(path: Path, windows: bool) -> None:
    with path.open('rb') as binary:
        header = binary.read(64)
        if windows:
            if header[:2] == b'MZ':
                binary.seek(struct.unpack_from('<I', header, 60)[0])
                pe = binary.read(26)
                if (pe[:6] == b'PE\0\0\x64\x86' and pe[23] & 0x20
                        and pe[24:] == b'\x0b\x02'):
                    return
            raise ValueError(f'{path}: expected an x64 PE32+ DLL')
        if header[:6] != b'\x7fELF\x02\x01' or header[16:20] != b'\x03\x00\xb7\x00':
            raise ValueError(f'{path}: expected an AArch64 ELF shared library')


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--win', type=Path, required=True)
    parser.add_argument('--android', type=Path, required=True)
    parser.add_argument('--dist', type=Path, default=Path('dist'), help='Write both packages here')
    args = parser.parse_args()
    project = Path(__file__).resolve().parent
    meta = json.loads((project / 'mod.json').read_text(encoding='utf-8'))
    mod_id = meta['id']
    if mod_id != 'rueditor.localization' or meta['gd'] != {'win': '2.2091', 'android': '2.2091'}:
        raise ValueError('Expected Russian GD (rueditor.localization) for GD 2.2091')

    # Link the actual repository, including forks, without guessing an account
    # name or altering the tracked manifest when building locally.
    if os.getenv('GITHUB_ACTIONS') == 'true':
        if os.getenv('GITHUB_REF_TYPE') == 'tag' and os.environ['GITHUB_REF_NAME'] != meta['version']:
            parser.error('The release tag must match the version in mod.json')
        repo = f"{os.environ['GITHUB_SERVER_URL']}/{os.environ['GITHUB_REPOSITORY']}"
        meta['links']['source'] = repo
        meta['issues'] = {'info': 'Сообщить об ошибке перевода или интерфейса', 'url': repo + '/issues'}

    files = {name: project / name for name in ('about.md', 'changelog.md', 'logo.png')}
    for suffix, module in (('.dll', args.win), ('.android64.so', args.android)):
        check_library(module, suffix == '.dll')
        files[mod_id + suffix] = module
    for pattern in meta['resources']['files']:
        for path in sorted(project.glob(pattern)):
            if path.is_file():
                files[f'resources/{mod_id}/{path.name}'] = path

    filename = mod_id + '.geode'
    write_package(args.dist / filename, meta, files, 'Windows x64 + Android ARM64')
    android = dict(meta, gd={'android': meta['gd']['android']})
    mobile = {name: path for name, path in files.items() if not name.endswith('.dll')}
    write_package(args.dist / 'Android-ARM64' / filename, android, mobile, 'Android ARM64')


def write_package(output, meta, files, platforms):
    # Geode reads mod.json directly at the archive root, before extraction.
    output.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(dir=output.parent, delete=False) as temp:
        partial = Path(temp.name)
    try:
        with ZipFile(partial, 'w', ZIP_DEFLATED, compresslevel=5, allowZip64=False) as archive:
            archive.writestr('mod.json', json.dumps(meta, ensure_ascii=False, indent=2) + '\n')
            for name, path in files.items():
                archive.write(path, name)
        with ZipFile(partial) as archive:
            bad = archive.testzip()
            if bad is not None:
                raise ValueError(f'Corrupt member: {bad}')
        partial.replace(output)
    finally:
        partial.unlink(missing_ok=True)
    print(f"{output}: {meta['version']}, {platforms}, {len(files) + 1} files")


if __name__ == '__main__':
    main()
