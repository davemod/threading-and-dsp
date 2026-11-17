"""Build a Debug lesson format and optionally prepare its macOS debug launch."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build'
PRODUCT = 'Threading and DSP'


def prepare_reaper():
    bundle = BUILD / 'Lesson_artefacts/Debug/VST3' / (PRODUCT + '.vst3')
    installed = Path.home() / 'Library/Audio/Plug-Ins/VST3' / bundle.name
    installed.parent.mkdir(parents=True, exist_ok=True)
    if installed.is_symlink() or installed.exists():
        if installed.resolve() != bundle.resolve():
            raise RuntimeError(f'A different plugin already exists at {installed}')
    else:
        installed.symlink_to(bundle, target_is_directory=True)

    project = BUILD / 'launch/lesson.rpp'
    project.parent.mkdir(exist_ok=True)
    if not project.exists():
        shutil.copyfile(ROOT / 'tools/lesson.rpp', project)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('format', choices=['Standalone', 'VST3'])
    parser.add_argument('--launch', action='store_true')
    args = parser.parse_args()
    local_juce = ROOT.parent / '2610 JUCE 1/dependencies/JUCE'
    configure = ['cmake', '-S', str(ROOT), '-B', str(BUILD), '-G', 'Ninja', '-DCMAKE_BUILD_TYPE=Debug']
    if os.environ.get('JUCE_DIR'):
        configure.append('-DJUCE_DIR=' + os.environ['JUCE_DIR'])
    elif (local_juce / 'CMakeLists.txt').is_file():
        configure.append('-DJUCE_DIR=' + str(local_juce))
    subprocess.run(configure, check=True)
    subprocess.run(['cmake', '--build', str(BUILD), '--target', 'Lesson_' + args.format,
                    '--parallel', '8'], check=True)
    if args.launch and args.format == 'VST3':
        prepare_reaper()


if __name__ == '__main__':
    main()
