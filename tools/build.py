"""Build a Debug lesson format and optionally prepare its macOS debug launch."""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build'
PRODUCT = 'Threading and DSP'


def make_graph(bundle, graph_path):
    if graph_path.exists():
        # Keep the graph and plugin state that the lecturer saved in AudioPluginHost.
        graph = ET.parse(graph_path)
        for plugin in graph.findall('./FILTER/PLUGIN'):
            if plugin.get('format') == 'VST3' and plugin.get('name') == PRODUCT and plugin.get('file') != str(bundle):
                plugin.set('file', str(bundle))
                graph.write(graph_path, encoding='utf-8', xml_declaration=True)
        return
    manifest = (bundle / 'Contents/Resources/moduleinfo.json').read_text()
    # The VST3 manifest permits trailing commas. The first class is the audio module.
    cid = re.search(r'"CID"\s*:\s*"([0-9A-Fa-f]{32})"\s*,\s*"Category"\s*:\s*"Audio Module Class"', manifest)
    if not cid:
        raise ValueError('Audio module class missing from VST3 manifest')
    uid = 0
    for word in struct.unpack('>4I', bytes.fromhex(cid[1])):
        uid = (uid * 31 + word) & 0xffffffff

    graph = ET.Element('FILTERGRAPH')
    for number, name in enumerate(['Audio Input', PRODUCT, 'Audio Output'], 1):
        node = ET.SubElement(graph, 'FILTER', uid=str(number), x=str(number / 4), y='0.5')
        if number == 2:
            node.set('uiopen_Normal', '1')
            node.set('uiLastX_Normal', '120')
            node.set('uiLastY_Normal', '150')
            ET.SubElement(node, 'PLUGIN', name=name, format='VST3', file=str(bundle), uniqueId=f'{uid:x}')
        else:
            ET.SubElement(node, 'PLUGIN', name=name, format='Internal')
    for channel in ('0', '1'):
        ET.SubElement(graph, 'CONNECTION', srcFilter='2', srcChannel=channel, dstFilter='3', dstChannel=channel)
    ET.ElementTree(graph).write(graph_path, encoding='utf-8', xml_declaration=True)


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
    targets = ['Lesson_' + args.format]
    if args.launch and args.format == 'VST3':
        targets.append('AudioPluginHost')
    subprocess.run(['cmake', '--build', str(BUILD), '--target', *targets, '--parallel', '8'], check=True)
    if not args.launch:
        return
    launch = BUILD / 'launch'
    launch.mkdir(exist_ok=True)
    products = BUILD / 'Lesson_artefacts/Debug'
    if args.format == 'Standalone':
        program = products / 'Standalone' / (PRODUCT + '.app') / 'Contents/MacOS' / PRODUCT
    else:
        program = next(BUILD.glob('**/AudioPluginHost.app/Contents/MacOS/AudioPluginHost'))
        make_graph(products / 'VST3' / (PRODUCT + '.vst3'), launch / 'lesson.filtergraph')
    if not program.is_file():
        raise FileNotFoundError(program)
    link = launch / args.format
    link.unlink(missing_ok=True)
    link.symlink_to(program)


if __name__ == '__main__':
    main()
