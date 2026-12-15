#!/usr/bin/env python3
import argparse
import json
import math
import struct
import sys
import zlib
from collections import Counter
from pathlib import Path

PRIM_STRIPS = 0
PRIM_BONE_STRIPS = 1
PRIM_SPRITES_ARRAY = 2
PRIM_WIRE_STRIPS = 3
PRIM_SPLINES = 4
PRIM_BONE_VARIANT = 5
PRIM_STRIPS_DOT3 = 6
PRIM_OBJECT_HEADER = 7
PRIM_SCATTER = 9
PRIM_SHADOW_MESH = 10
PRIM_WATER_PATCH = 11
PRIM_LIGHT = 12

TYPE_NAMES = {
    PRIM_STRIPS: 'strips',
    PRIM_BONE_STRIPS: 'bone_strips',
    PRIM_SPRITES_ARRAY: 'sprites_array',
    PRIM_WIRE_STRIPS: 'wire_strips',
    PRIM_SPLINES: 'splines',
    PRIM_BONE_VARIANT: 'bone_variant',
    PRIM_STRIPS_DOT3: 'strips_dot3',
    PRIM_OBJECT_HEADER: 'object_header',
    PRIM_SCATTER: 'scatter',
    PRIM_SHADOW_MESH: 'shadow_mesh',
    PRIM_WATER_PATCH: 'water_patch',
    PRIM_LIGHT: 'light',
}

RECORD_SIZES = {
    PRIM_STRIPS: 0x48,
    PRIM_WIRE_STRIPS: 0x48,
    PRIM_SPLINES: 0x50,
    PRIM_BONE_STRIPS: 0x90,
    PRIM_BONE_VARIANT: 0x20,
    PRIM_STRIPS_DOT3: 0x60,
}

LIGHT_SIZES = {0: 0x50, 1: 0x40, 2: 0x58, 3: 0x40, 4: 0x40}
SPRITE_TYPES = {1, 3, 4, 5, 6, 7}

DRAW_SETUP_FIELDS = (
    ('lDrawDestination', 'B'), ('lPackType', 'B'), ('lType', 'H'), ('lTextureId', 'H'),
    ('lDrawEntryId', 'H'), ('lNextPrim', 'I'), ('lLODControl', 'B'), ('lBias', 'B'),
    ('lVariantId', 'H'), ('lDrawMode', 'I'), ('lDiffuseColor', 'I'), ('lTempHeader', 'I'),
)
STRIPS_FIELDS = DRAW_SETUP_FIELDS + (
    ('lNrStrips', 'H'), ('lNrEntries', 'H'), ('lVertices', 'I'), ('lColors', 'I'), ('lKeys', 'I'),
    ('lInsideCheckData', 'I'), ('lColiId', 'I'), ('lColiBits', 'I'), ('lUVCds', 'I'),
    ('lPrimChunks', 'I'), ('lRigidBoneId', 'B'), ('lZOffset', 'B'), ('lAlphaCutoff', 'B'),
    ('lNrChunks', 'B'), ('fUVScale', 'f'),
)
DOT3_FIELDS = STRIPS_FIELDS + (
    ('lTangents', 'I'), ('lBiNormals', 'I'), ('lSpecularColor', 'I'), ('fDisableDot3AtDistSq', 'f'),
    ('fDisableSpecularAtDistSq', 'f'), ('lNormalMapId', 'H'), ('lSpecularMapId', 'H'),
)
BONE_FIELDS = STRIPS_FIELDS + (
    ('lTotalNumBones', 'H'), ('lNrCopyBones', 'H'), ('lNumVariants', 'B'), ('lStateModel', 'B'),
    ('lPad0', 'B'), ('lPad1', 'B'), ('lLocalBonesQuats', 'I'), ('lLocalBones', 'I'), ('lGlobalBones', 'I'),
    ('lParentBones', 'I'), ('lInvertGlobalBones', 'I'), ('lConvBones', 'I'), ('lVU1Weights', 'I'),
    ('lCopyBones', 'I'), ('lBoneDefinitions', 'I'), ('lBoneIdToIndexLookup', 'I'), ('lVariantArray', 'I'),
    ('lBoneIdToIndexLookup2', 'I'), ('lBoneIndexToIdLookup2', 'I'), ('lBoneIdToPosLookup', 'I'),
    ('lBonePoseHeader', 'I'), ('lParentLookup', 'I'),
)
VARIANT_FIELDS = DRAW_SETUP_FIELDS + (('lPrim', 'I'),)
SPLINE_FIELDS = STRIPS_FIELDS + (('lSplineVertices', 'I'), ('lSplineIndices', 'I'))

UNPACK_V4_8 = 0x6e
UNPACK_V4_16 = 0x6d
UNPACK_FLG = 0x8000
NORMAL_SCALE = struct.unpack('<f', struct.pack('<f', 0.0158730149269104))[0]
TANGENT_SCALE = struct.unpack('<f', struct.pack('<f', 1.0 / 127.0))[0]
WHITE = (0x80, 0x80, 0x80, 0x80)
BONE_VERTEX_ADDRESS = 0x5d


def f32(value):
    return struct.unpack('<f', struct.pack('<f', value))[0]


def load_prm(path):
    data = Path(path).read_bytes()
    table, count, used = struct.unpack_from('<3I', data, 0)
    handles = []
    for handle in range(count):
        offset, size, refs, _ = struct.unpack_from('<4I', data, table + 16 * handle)
        handles.append((offset, size, refs))
    return {'path': str(path), 'data': data, 'handles': handles, 'used': used}


def handle_offset(prm, handle):
    index = handle & 0x7fffffff
    if index == 0 or index >= len(prm['handles']):
        return None
    offset, size, refs = prm['handles'][index]
    if not refs:
        return None
    return offset


def handle_size(prm, handle):
    index = handle & 0x7fffffff
    if index == 0 or index >= len(prm['handles']):
        return 0
    return prm['handles'][index][1]


def read_fields(data, offset, fields):
    fmt = '<' + ''.join(code for _, code in fields)
    values = struct.unpack_from(fmt, data, offset)
    return dict(zip((name for name, _ in fields), values))


def fields_for_type(prim_type):
    if prim_type == PRIM_BONE_STRIPS:
        return BONE_FIELDS
    if prim_type == PRIM_STRIPS_DOT3:
        return DOT3_FIELDS
    if prim_type == PRIM_SPLINES:
        return SPLINE_FIELDS
    if prim_type == PRIM_BONE_VARIANT:
        return VARIANT_FIELDS
    return STRIPS_FIELDS


def record_header(prm, handle):
    offset = handle_offset(prm, handle)
    if offset is None or handle_size(prm, handle) < 8:
        return None
    return read_fields(prm['data'], offset, DRAW_SETUP_FIELDS[:6])


def read_record(prm, handle):
    header = record_header(prm, handle)
    if header is None:
        return None
    prim_type = header['lType']
    if prim_type not in RECORD_SIZES or handle_size(prm, handle) < RECORD_SIZES[prim_type]:
        return None
    record = read_fields(prm['data'], handle_offset(prm, handle), fields_for_type(prim_type))
    record['handle'] = handle
    return record


def chunk_size(prim_type):
    return 0x24 if prim_type == PRIM_BONE_STRIPS else 0x1c


def read_chunks(prm, record):
    offset = handle_offset(prm, record['lPrimChunks'])
    stride = chunk_size(record['lType'])
    chunks = []
    for index in range(record['lNrChunks']):
        base = offset + index * stride
        vertex_size, uv_size, strips, elems, lengths, scale = struct.unpack_from('<BBBBIf', prm['data'], base)
        sphere = struct.unpack_from('<4f', prm['data'], base + 12)
        chunk = {'m_lDMAVertexSize': vertex_size, 'm_lDMAUVSize': uv_size, 'm_lNrStrips': strips,
                 'm_lNrElems': elems, 'm_lLengths': lengths, 'm_fVertexScale': scale, 'm_vSphere': sphere}
        if stride == 0x24:
            chunk['m_lWeights'], chunk['m_lWeightsSize'] = struct.unpack_from('<II', prm['data'], base + 0x1c)
        chunks.append(chunk)
    return chunks


def unpack_code(word):
    return {'cmd': (word >> 24) & 0xff, 'num': (word >> 16) & 0xff, 'flg': word & 0x8000,
            'usn': word & 0x4000, 'addr': word & 0x3ff}


def check_stream_header(prm, offset, elems):
    if offset is None:
        return 'missing stream'
    code = unpack_code(struct.unpack_from('<I', prm['data'], offset + 28)[0])
    if code['cmd'] not in (UNPACK_V4_8, UNPACK_V4_16):
        return 'unpack command %#x' % code['cmd']
    if code['num'] != elems or not code['flg'] or code['usn']:
        return 'unpack header %#x' % struct.unpack_from('<I', prm['data'], offset + 28)[0]
    return None


def validate_streams(prm, record, chunks, vertices_handle, uvs_handle):
    vertex_offset = handle_offset(prm, vertices_handle)
    uv_offset = handle_offset(prm, uvs_handle)
    if vertex_offset is None:
        return 'missing vertex stream'
    if uvs_handle and uv_offset is None:
        return 'missing uv stream'
    vertex_end = vertex_offset + handle_size(prm, vertices_handle)
    uv_end = uv_offset + handle_size(prm, uvs_handle) if uv_offset is not None else 0
    for chunk in chunks:
        error = check_stream_header(prm, vertex_offset, chunk['m_lNrElems'])
        if error:
            return 'vertex ' + error
        vertex_offset += chunk['m_lDMAVertexSize'] * 16
        if vertex_offset > vertex_end:
            return 'vertex stream shorter than the chunk sizes'
        if uv_offset is None:
            continue
        error = check_stream_header(prm, uv_offset, chunk['m_lNrElems'])
        if error:
            return 'uv ' + error
        uv_offset += chunk['m_lDMAUVSize'] * 16
        if uv_offset > uv_end:
            return 'uv stream shorter than the chunk sizes'
    return None


def validate_strips(prm, record):
    if record['lNrChunks'] == 0:
        if record['lNrStrips'] or record['lNrEntries'] or record['lVertices'] or record['lPrimChunks']:
            return 'no chunks'
        if record['lNextPrim'] and record_header(prm, record['lNextPrim']) is None:
            return 'no chunks'
        return None
    if handle_offset(prm, record['lPrimChunks']) is None:
        return 'missing chunk table'
    if handle_size(prm, record['lPrimChunks']) < record['lNrChunks'] * chunk_size(record['lType']):
        return 'short chunk table'
    chunks = read_chunks(prm, record)
    for chunk in chunks:
        lengths = handle_offset(prm, chunk['m_lLengths'])
        if lengths is None:
            return 'missing strip lengths'
        if sum(prm['data'][lengths:lengths + chunk['m_lNrStrips']]) != chunk['m_lNrElems']:
            return 'strip lengths do not sum to the element count'
    error = validate_streams(prm, record, chunks, record['lVertices'], record['lUVCds'])
    if error:
        return error
    if record['lKeys'] and record['lType'] != PRIM_BONE_STRIPS:
        offset = handle_offset(prm, record['lKeys'])
        if offset is None:
            return 'missing key table'
        count = struct.unpack_from('<H', prm['data'], offset)[0]
        for key in range(count):
            key_vertices, key_uvs, _ = struct.unpack_from('<3I', prm['data'], offset + 8 + 12 * key)
            error = validate_streams(prm, record, chunks, key_vertices or record['lVertices'], key_uvs or record['lUVCds'])
            if error:
                return 'key %d %s' % (key, error)
    return None


def classify(prm):
    records = {}
    other = {}
    for handle in range(1, len(prm['handles'])):
        header = record_header(prm, handle)
        if header is None:
            continue
        prim_type = header['lType']
        size = handle_size(prm, handle)
        if prim_type in RECORD_SIZES and size == (RECORD_SIZES[prim_type] + 15) & ~15:
            record = read_record(prm, handle)
            if prim_type == PRIM_BONE_VARIANT:
                target = read_record(prm, record['lPrim'])
                if target and target['lType'] == PRIM_BONE_STRIPS and validate_strips(prm, target) is None:
                    records[handle] = record
                continue
            if validate_strips(prm, record) is None:
                records[handle] = record
            continue
        kind = classify_other(prm, handle, header, size)
        if kind is not None:
            other[handle] = kind
    return records, other


def classify_other(prm, handle, header, size):
    data = prm['data']
    offset = handle_offset(prm, handle)
    prim_type = header['lType']
    if prim_type == PRIM_SPRITES_ARRAY and size == 0x20 and header['lPackType'] == 1:
        sprite_type = struct.unpack_from('<I', data, offset + 0xc)[0]
        if sprite_type in SPRITE_TYPES:
            return {'lType': prim_type, 'lPackType': header['lPackType'], 'detail': 'sprite type %d' % sprite_type}
    if prim_type == PRIM_SHADOW_MESH and size == 0x60:
        triangles, = struct.unpack_from('<I', data, offset + 0x38)
        stream_size, stream = struct.unpack_from('<iI', data, offset + 0x58)
        if stream and handle_offset(prm, stream) is not None and handle_size(prm, stream) == stream_size:
            return {'lType': prim_type, 'lPackType': header['lPackType'], 'detail': '%d triangles' % triangles,
                    'triangles': triangles}
    if prim_type == PRIM_LIGHT and header['lPackType'] == 0:
        light_type = data[offset + 0xc]
        if light_type in LIGHT_SIZES and size == (LIGHT_SIZES[light_type] + 15) & ~15:
            return {'lType': prim_type, 'lPackType': 0, 'detail': 'light type %d' % light_type}
    if prim_type == PRIM_WATER_PATCH and header['lPackType'] == 0 and size == 0x50:
        temp_header = struct.unpack_from('<I', data, offset + 0x18)[0]
        if handle_size(prm, temp_header) >= 0xc4:
            return {'lType': prim_type, 'lPackType': 0, 'detail': 'water patch'}
    if prim_type == PRIM_SCATTER and header['lPackType'] == 1 and size == 0xa0:
        return {'lType': prim_type, 'lPackType': 1, 'detail': 'scatter'}
    return None


def find_roots(records):
    referenced = set()
    for handle, record in records.items():
        if record['lNextPrim']:
            referenced.add(record['lNextPrim'])
    return [handle for handle in sorted(records) if handle not in referenced]


def unpack_stream(prm, offset, elems):
    data = prm['data']
    start = list(struct.unpack_from('<4i', data, offset))
    code = unpack_code(struct.unpack_from('<I', data, offset + 28)[0])
    if code['cmd'] == UNPACK_V4_8:
        fmt, step, bits = '<4b', 4, 8
    else:
        fmt, step, bits = '<4h', 8, 16
    position = offset + 32
    values = []
    for _ in range(elems):
        delta = struct.unpack_from(fmt, data, position)
        position += step
        start = [start[i] + delta[i] for i in range(4)]
        values.append(tuple(start))
    return values, bits, code['addr']


def color_from_word(word):
    return (word & 0xff, (word >> 8) & 0xff, (word >> 16) & 0xff, (word >> 24) & 0xff)


def color_from_half(half):
    return ((half & 0x1f) << 3, ((half >> 5) & 0x1f) << 3, ((half >> 10) & 0x1f) << 3, 0x80 if half & 0x8000 else 0)


def decode_colors(prm, colors, chunks, sixteen):
    offset = handle_offset(prm, colors)
    result = []
    for chunk in chunks:
        elems = chunk['m_lNrElems']
        if offset is None:
            result.extend([WHITE] * elems)
            continue
        if sixteen:
            for index in range(elems):
                result.append(color_from_half(struct.unpack_from('<H', prm['data'], offset + 2 * index)[0]))
            offset += elems * 2
        else:
            for index in range(elems):
                result.append(color_from_word(struct.unpack_from('<I', prm['data'], offset + 4 * index)[0]))
            offset += elems * 4
    return result


def decode_int8_vectors(prm, handle, count):
    offset = handle_offset(prm, handle)
    if offset is None:
        return [(0.0, 0.0, 0.0)] * count
    result = []
    for index in range(count):
        x, y, z, _ = struct.unpack_from('<4b', prm['data'], offset + 4 * index)
        result.append((f32(x * TANGENT_SCALE), f32(y * TANGENT_SCALE), f32(z * TANGENT_SCALE)))
    return result


def decode_streams(prm, record, chunks, vertices_handle, uvs_handle, colors_handle, colors16, stats):
    vertex_offset = handle_offset(prm, vertices_handle)
    uv_offset = handle_offset(prm, uvs_handle)
    fuv = record['fUVScale']
    out = []
    for chunk in chunks:
        elems = chunk['m_lNrElems']
        positions, vertex_bits, vertex_addr = unpack_stream(prm, vertex_offset, elems)
        stats['vertex_bits'][vertex_bits] += 1
        if uv_offset is None:
            uvs = [(0, 0, 0, 0)] * elems
            uv_addr = None
        else:
            uvs, uv_bits, uv_addr = unpack_stream(prm, uv_offset, elems)
            stats['uv_bits'][uv_bits] += 1
            uv_offset += chunk['m_lDMAUVSize'] * 16
        if record['lType'] == PRIM_BONE_STRIPS:
            stats['addresses'][(vertex_addr, uv_addr)] += 1
        else:
            stats['addresses'][(vertex_addr - elems, uv_addr - elems if uv_addr is not None else None)] += 1
        scale = chunk['m_fVertexScale']
        for position, uv in zip(positions, uvs):
            out.append({
                'p': (f32(position[0] * scale), f32(position[1] * scale), f32(position[2] * scale)),
                'n': (f32(uv[2] * NORMAL_SCALE), f32(uv[3] * NORMAL_SCALE), f32(position[3] * NORMAL_SCALE)),
                'raw_n': (uv[2], uv[3], position[3]),
                'uv': (f32(uv[0] * fuv), f32(uv[1] * fuv)),
            })
        vertex_offset += chunk['m_lDMAVertexSize'] * 16
    colors = decode_colors(prm, colors_handle, chunks, colors16)
    for vertex, color in zip(out, colors):
        vertex['c'] = color
    return out


def strip_triangles(prm, record, chunks):
    triangles = []
    draw_strips = record['lNrStrips']
    limited = record['lType'] in (PRIM_STRIPS, PRIM_WIRE_STRIPS, PRIM_SPLINES)
    base = 0
    for chunk in chunks:
        lengths_offset = handle_offset(prm, chunk['m_lLengths'])
        lengths = prm['data'][lengths_offset:lengths_offset + chunk['m_lNrStrips']]
        first = base
        for length in lengths:
            if limited and draw_strips <= 0:
                break
            draw_strips -= 1
            for index in range(length - 2):
                a = first + index
                if index & 1:
                    triangles.append((a, a + 1, a + 2))
                else:
                    triangles.append((a, a + 2, a + 1))
            first += length
        base += chunk['m_lNrElems']
    return triangles


def copy_bone_slots(prm, record, problems):
    offset = handle_offset(prm, record['lCopyBones'])
    slots = []
    if offset is None:
        problems.append('no copy-bones list')
        return slots
    for index in range(record['lNrCopyBones']):
        rows, first = struct.unpack_from('<II', prm['data'], offset + 8 * index)
        if rows % 4 or first % 16:
            problems.append('copy-bones entry %d not whole matrices (%d rows at %d)' % (index, rows, first))
        for bone in range(rows // 4):
            slots.append(first // 16 + bone)
    return slots


def decode_weights(prm, record, chunks, vertices, slots, problems, stats):
    weights_base = handle_offset(prm, record['lVU1Weights'])
    base = 0
    for chunk_index, chunk in enumerate(chunks):
        elems = chunk['m_lNrElems']
        start = weights_base + chunk['m_lWeights']
        block = prm['data'][start:start + chunk['m_lWeightsSize']]
        doubles_start = (block[0] - 2) * 4
        doubles, triples, quads = block[1], block[2], block[3]
        assigned = {}
        position = 4
        while position + 1 < doubles_start and block[position] != 0xff:
            assigned[block[position]] = ((block[position + 1],), ())
            position += 2
            stats['bone_counts'][1] += 1
        position = doubles_start
        for _ in range(doubles):
            v, a, w, b = block[position:position + 4]
            assigned[v] = ((a, b), (w,))
            position += 4
            stats['bone_counts'][2] += 1
        for _ in range(triples):
            v, wa, wb, a, b, c = block[position:position + 6]
            assigned[v] = ((a, b, c), (wa, wb))
            position += 8
            stats['bone_counts'][3] += 1
        for _ in range(quads):
            v, wa, wb, wc, a, b, c, d = block[position:position + 8]
            assigned[v] = ((a, b, c, d), (wa, wb, wc))
            position += 8
            stats['bone_counts'][4] += 1
        while position + 1 < len(block) and block[position] != 0xff:
            source, target = block[position], block[position + 1]
            if source not in assigned:
                problems.append('chunk %d copy from unassigned vertex byte %d' % (chunk_index, source))
            elif source // 2 < elems and target // 2 < elems:
                assigned[target] = assigned[source]
                same = vertices[base + source // 2]['p'] == vertices[base + target // 2]['p']
                stats['copies_same_position' if same else 'copies_other_position'] += 1
            position += 2
            stats['bone_counts']['copy'] += 1
        if sorted(assigned) != list(range(0, 2 * elems, 2)):
            problems.append('chunk %d weights cover %d of %d vertices' % (chunk_index, len(assigned), elems))
        for byte, (slot_bytes, weights) in assigned.items():
            if byte & 1 or byte // 2 >= elems:
                problems.append('chunk %d vertex byte %d outside %d elements' % (chunk_index, byte, elems))
                continue
            bones = []
            for slot_byte in slot_bytes:
                if slot_byte & 3 or slot_byte // 4 >= len(slots):
                    problems.append('chunk %d slot byte %d outside %d copied bones' % (chunk_index, slot_byte, len(slots)))
                    bones.append(0)
                else:
                    bones.append(slots[slot_byte // 4])
            last = max(0, 255 - sum(weights))
            if sum(weights) > 255:
                problems.append('chunk %d weights sum above 255' % chunk_index)
            values = list(weights) + [last]
            vertex = vertices[base + byte // 2]
            vertex['bones'] = tuple(bones + [0] * (4 - len(bones)))
            vertex['weights'] = tuple(values + [0] * (4 - len(values)))
        base += elems
    for vertex in vertices:
        if 'bones' not in vertex:
            vertex['bones'] = (0, 0, 0, 0)
            vertex['weights'] = (0, 0, 0, 0)


def submesh_material(record, mesh_record):
    fields = {}
    for name in ('lDrawDestination', 'lPackType', 'lType', 'lTextureId', 'lLODControl', 'lBias', 'lVariantId',
                 'lDrawMode', 'lDiffuseColor', 'lTempHeader'):
        fields[name] = record[name]
    for name in ('lRigidBoneId', 'lZOffset', 'lAlphaCutoff', 'lNrChunks', 'lColiBits', 'fUVScale'):
        fields[name] = mesh_record[name]
    fields['lNormalMapId'] = mesh_record.get('lNormalMapId', 0)
    fields['lSpecularMapId'] = mesh_record.get('lSpecularMapId', 0)
    fields['lSpecularColor'] = mesh_record.get('lSpecularColor', 0)
    fields['fDisableDot3AtDistSq'] = mesh_record.get('fDisableDot3AtDistSq', 0.0)
    fields['fDisableSpecularAtDistSq'] = mesh_record.get('fDisableSpecularAtDistSq', 0.0)
    return fields


FLAG_NORMALS = 1
FLAG_COLORS = 2
FLAG_COLORS16 = 4
FLAG_BONES = 8
FLAG_RIGID_BONE = 0x10
FLAG_TANGENTS = 0x20
FLAG_KEYS = 0x40
FLAG_VARIANT = 0x80
FLAG_UVS = 0x100
FLAG_HIDDEN = 0x200
DRAWMODE_HIDDEN = 0x800000
DRAWMODE_ONE_SIDED = 0x4000000


def decode_subprim(prm, handle, stats):
    record = read_record(prm, handle)
    mesh_record = record
    flags = 0
    if record['lType'] == PRIM_BONE_VARIANT:
        mesh_record = read_record(prm, record['lPrim'])
        flags |= FLAG_VARIANT
    problems = []
    chunks = read_chunks(prm, mesh_record)
    colors16 = bool(mesh_record['lColors'] & 0x80000000)
    vertices = decode_streams(prm, mesh_record, chunks, mesh_record['lVertices'], mesh_record['lUVCds'],
                              mesh_record['lColors'], colors16, stats)
    if mesh_record['lUVCds']:
        flags |= FLAG_UVS
    if record['lDrawMode'] & DRAWMODE_HIDDEN:
        flags |= FLAG_HIDDEN
    if mesh_record['lColors']:
        flags |= FLAG_COLORS
        if colors16:
            flags |= FLAG_COLORS16
    if any(vertex['raw_n'] != (0, 0, 0) for vertex in vertices):
        flags |= FLAG_NORMALS
    triangles = strip_triangles(prm, mesh_record, chunks)
    if mesh_record['lType'] == PRIM_BONE_STRIPS and chunks:
        flags |= FLAG_BONES
        slots = copy_bone_slots(prm, mesh_record, problems)
        decode_weights(prm, mesh_record, chunks, vertices, slots, problems, stats)
    else:
        for vertex in vertices:
            vertex['bones'] = (0, 0, 0, 0)
            vertex['weights'] = (0, 0, 0, 0)
    if mesh_record['lPackType'] == 8 and mesh_record['lType'] != PRIM_BONE_STRIPS:
        flags |= FLAG_RIGID_BONE
    if mesh_record['lType'] == PRIM_STRIPS_DOT3:
        flags |= FLAG_TANGENTS
        tangents = decode_int8_vectors(prm, mesh_record['lTangents'], len(vertices))
        binormals = decode_int8_vectors(prm, mesh_record['lBiNormals'], len(vertices))
        for vertex, tangent, binormal in zip(vertices, tangents, binormals):
            vertex['t'] = tangent
            vertex['b'] = binormal
    for vertex in vertices:
        vertex.setdefault('t', (0.0, 0.0, 0.0))
        vertex.setdefault('b', (0.0, 0.0, 0.0))
    keys = []
    key_header = None
    if mesh_record['lKeys'] and mesh_record['lType'] != PRIM_BONE_STRIPS:
        flags |= FLAG_KEYS
        offset = handle_offset(prm, mesh_record['lKeys'])
        key_count, frame_start, frame_end, frame_step = struct.unpack_from('<4H', prm['data'], offset)
        key_header = {'lNrKeys': key_count, 'lFrameStart': frame_start, 'lFrameEnd': frame_end, 'lFrameStep': frame_step}
        for key in range(key_count):
            key_vertices, key_uvs, key_colors = struct.unpack_from('<3I', prm['data'], offset + 8 + 12 * key)
            decoded = decode_streams(prm, mesh_record, chunks, key_vertices or mesh_record['lVertices'],
                                     key_uvs or mesh_record['lUVCds'], key_colors & 0x7fffffff,
                                     bool(key_colors & 0x80000000), stats)
            for vertex, base_vertex in zip(decoded, vertices):
                vertex['bones'] = base_vertex['bones']
                vertex['weights'] = base_vertex['weights']
                vertex['t'] = base_vertex['t']
                vertex['b'] = base_vertex['b']
            keys.append(decoded)
            stats['key_streams'][(key_vertices != mesh_record['lVertices'], key_uvs != mesh_record['lUVCds'],
                                  bool(key_colors), bool(key_colors & 0x80000000))] += 1
    material = submesh_material(record, mesh_record)
    material['lMeshPrim'] = mesh_record['handle']
    return {'handle': handle, 'material': material, 'flags': flags, 'chunks': chunks, 'vertices': vertices,
            'triangles': triangles, 'keys': keys, 'key_header': key_header, 'problems': problems,
            'mesh_record': mesh_record}


def decode_prim(prm, records, root, stats):
    submeshes = []
    skipped = []
    handle = root
    seen = set()
    while handle and handle not in seen:
        seen.add(handle)
        if handle in records:
            submeshes.append(decode_subprim(prm, handle, stats))
            handle = records[handle]['lNextPrim']
            continue
        header = record_header(prm, handle)
        if header is None or header['lType'] not in TYPE_NAMES:
            skipped.append({'handle': handle, 'lType': header['lType'] if header else None, 'chain_end': True})
            break
        if header['lType'] in RECORD_SIZES:
            return submeshes, skipped, handle
        skipped.append({'handle': handle, 'lType': header['lType']})
        handle = header['lNextPrim']
    return submeshes, skipped, None


def vertex_bytes(vertex):
    return struct.pack('<8f4B4B4B6f', *vertex['p'], *vertex['n'], *vertex['uv'], *vertex['c'],
                       *vertex['bones'], *vertex['weights'], *vertex['t'], *vertex['b'])


def fnv1a(data, value=0xcbf29ce484222325):
    for byte in data:
        value ^= byte
        value = (value * 0x100000001b3) & 0xffffffffffffffff
    return value


def submesh_hash(submesh):
    material = submesh['material']
    header = struct.pack('<IIHBBHHBBBBBBHHIIIIIfffI', submesh['handle'], material['lMeshPrim'], material['lType'],
                         material['lDrawDestination'], material['lPackType'], material['lTextureId'],
                         material['lVariantId'], material['lLODControl'], material['lBias'],
                         material['lRigidBoneId'], material['lZOffset'], material['lAlphaCutoff'],
                         material['lNrChunks'], material['lNormalMapId'], material['lSpecularMapId'],
                         material['lDrawMode'], material['lDiffuseColor'], material['lSpecularColor'],
                         material['lTempHeader'], material['lColiBits'], material['fUVScale'],
                         material['fDisableDot3AtDistSq'], material['fDisableSpecularAtDistSq'], submesh['flags'])
    key_header = submesh['key_header'] or {'lNrKeys': 0, 'lFrameStart': 0, 'lFrameEnd': 0, 'lFrameStep': 0}
    header += struct.pack('<IIH3H', len(submesh['vertices']), 3 * len(submesh['triangles']), key_header['lNrKeys'],
                          key_header['lFrameStart'], key_header['lFrameEnd'], key_header['lFrameStep'])
    value = fnv1a(header)
    for vertex in submesh['vertices']:
        value = fnv1a(vertex_bytes(vertex), value)
    for triangle in submesh['triangles']:
        value = fnv1a(struct.pack('<3H', *triangle), value)
    for key in submesh['keys']:
        for vertex in key:
            value = fnv1a(vertex_bytes(vertex), value)
    return value


def bounds(points):
    if not points:
        return None
    return [[min(p[i] for p in points) for i in range(len(points[0]))],
            [max(p[i] for p in points) for i in range(len(points[0]))]]


def winding_votes(submesh):
    agree = 0
    disagree = 0
    degenerate = 0
    vertices = submesh['vertices']
    for a, b, c in submesh['triangles']:
        pa, pb, pc = vertices[a]['p'], vertices[b]['p'], vertices[c]['p']
        u = [pb[i] - pa[i] for i in range(3)]
        v = [pc[i] - pa[i] for i in range(3)]
        face = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        if abs(face[0]) + abs(face[1]) + abs(face[2]) < 1e-9:
            degenerate += 1
            continue
        normal = [vertices[a]['n'][i] + vertices[b]['n'][i] + vertices[c]['n'][i] for i in range(3)]
        dot = sum(face[i] * normal[i] for i in range(3))
        if dot > 0:
            agree += 1
        elif dot < 0:
            disagree += 1
    return agree, disagree, degenerate


def submesh_summary(submesh):
    vertices = submesh['vertices']
    lengths = [math.sqrt(sum(x * x for x in v['raw_n'])) for v in vertices]
    agree, disagree, degenerate = winding_votes(submesh)
    summary = {
        'handle': submesh['handle'],
        'type': TYPE_NAMES.get(submesh['material']['lType'], submesh['material']['lType']),
        'material': submesh['material'],
        'flags': submesh['flags'],
        'chunks': len(submesh['chunks']),
        'strips': sum(chunk['m_lNrStrips'] for chunk in submesh['chunks']),
        'drawn_strips': submesh['mesh_record']['lNrStrips'],
        'vertices': len(vertices),
        'triangles': len(submesh['triangles']),
        'degenerate_triangles': degenerate,
        'winding_agree': agree,
        'winding_disagree': disagree,
        'position_bounds': bounds([v['p'] for v in vertices]),
        'uv_bounds': bounds([v['uv'] for v in vertices]),
        'normal_raw_length': [min(lengths), max(lengths)] if lengths else None,
        'color_bounds': bounds([v['c'] for v in vertices]),
        'problems': submesh['problems'],
    }
    if submesh['flags'] & FLAG_BONES:
        summary['bone_bounds'] = bounds([v['bones'] for v in vertices])
        summary['total_bones'] = submesh['mesh_record']['lTotalNumBones']
    if submesh['key_header']:
        summary['keys'] = submesh['key_header']
    if submesh['flags'] & FLAG_TANGENTS:
        summary['tangent_bounds'] = bounds([v['t'] for v in vertices])
        summary['binormal_bounds'] = bounds([v['b'] for v in vertices])
    return summary


def new_stats():
    return {'vertex_bits': Counter(), 'uv_bits': Counter(), 'addresses': Counter(), 'bone_counts': Counter(),
            'key_streams': Counter(), 'copies_same_position': 0, 'copies_other_position': 0}


def write_obj(path, submeshes):
    lines = ['# %s' % path.name]
    base = 1
    for index, submesh in enumerate(submeshes):
        vertices = submesh['vertices']
        lines.append('o sub%d_%d_tex%d' % (index, submesh['handle'], submesh['material']['lTextureId']))
        for vertex in vertices:
            lines.append('v %.6f %.6f %.6f' % vertex['p'])
        for vertex in vertices:
            lines.append('vt %.6f %.6f' % (vertex['uv'][0], 1.0 - vertex['uv'][1]))
        for vertex in vertices:
            lines.append('vn %.6f %.6f %.6f' % vertex['n'])
        for a, b, c in submesh['triangles']:
            lines.append('f %d/%d/%d %d/%d/%d %d/%d/%d' % (a + base, a + base, a + base, b + base, b + base, b + base,
                                                            c + base, c + base, c + base))
        base += len(vertices)
    path.write_text('\n'.join(lines) + '\n')


def write_png(path, width, height, pixels):
    rows = b''.join(b'\x00' + bytes(pixels[y * width * 3:(y + 1) * width * 3]) for y in range(height))

    def chunk(tag, body):
        return struct.pack('>I', len(body)) + tag + body + struct.pack('>I', zlib.crc32(tag + body) & 0xffffffff)

    header = struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)
    Path(path).write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(rows, 9)) +
                           chunk(b'IEND', b''))


def view_basis(up, yaw, pitch):
    if up == 'y':
        to_z_up = lambda p: (p[0], -p[2], p[1])
    else:
        to_z_up = lambda p: p
    cy, sy = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
    cp, sp = math.cos(math.radians(pitch)), math.sin(math.radians(pitch))

    def project(p):
        x, y, z = to_z_up(p)
        rx = cy * x - sy * y
        ry = sy * x + cy * y
        return (rx, sp * ry + cp * z, cp * ry - sp * z)

    return project


def render_tile(pixels, width, ox, oy, size, meshes, up, yaw, pitch, mode, cull):
    project = view_basis(up, yaw, pitch)
    points = []
    for vertices, triangles in meshes:
        for vertex in vertices:
            points.append(project(vertex['p']))
    if not points:
        return
    lo = [min(p[i] for p in points) for i in range(2)]
    hi = [max(p[i] for p in points) for i in range(2)]
    extent = max(hi[0] - lo[0], hi[1] - lo[1]) or 1.0
    scale = (size - 8) / extent
    cx = (lo[0] + hi[0]) / 2
    cy = (lo[1] + hi[1]) / 2
    depth = [float('inf')] * (size * size)
    light = (0.4, 0.75, 0.53)
    for vertices, triangles in meshes:
        screen = []
        for vertex in vertices:
            x, y, z = project(vertex['p'])
            screen.append(((x - cx) * scale + size / 2, size / 2 - (y - cy) * scale, z))
        for a, b, c in triangles:
            pa, pb, pc = screen[a], screen[b], screen[c]
            area = (pb[0] - pa[0]) * (pc[1] - pa[1]) - (pb[1] - pa[1]) * (pc[0] - pa[0])
            if area == 0:
                continue
            wa, wb, wc = vertices[a]['p'], vertices[b]['p'], vertices[c]['p']
            u = [project(wb)[i] - project(wa)[i] for i in range(3)]
            v = [project(wc)[i] - project(wa)[i] for i in range(3)]
            face = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
            length = math.sqrt(sum(x * x for x in face)) or 1.0
            front = area < 0
            if cull and not front:
                continue
            if mode == 'normal':
                n = [(vertices[a]['n'][i] + vertices[b]['n'][i] + vertices[c]['n'][i]) / 3 for i in range(3)]
                color = tuple(int(max(0, min(255, (x * 0.5 + 0.5) * 255))) for x in n)
            else:
                shade = abs(sum(face[i] / length * light[i] for i in range(3)))
                level = 0.25 + 0.75 * shade
                color = (int(200 * level), int(200 * level), int(210 * level)) if front else (int(230 * level), int(60 * level), int(50 * level))
            x0 = max(int(math.floor(min(pa[0], pb[0], pc[0]))), 0)
            x1 = min(int(math.ceil(max(pa[0], pb[0], pc[0]))), size - 1)
            y0 = max(int(math.floor(min(pa[1], pb[1], pc[1]))), 0)
            y1 = min(int(math.ceil(max(pa[1], pb[1], pc[1]))), size - 1)
            for py in range(y0, y1 + 1):
                for px in range(x0, x1 + 1):
                    sx, sy = px + 0.5, py + 0.5
                    w0 = (pb[0] - sx) * (pc[1] - sy) - (pb[1] - sy) * (pc[0] - sx)
                    w1 = (pc[0] - sx) * (pa[1] - sy) - (pc[1] - sy) * (pa[0] - sx)
                    w2 = (pa[0] - sx) * (pb[1] - sy) - (pa[1] - sy) * (pb[0] - sx)
                    if (w0 >= 0 and w1 >= 0 and w2 >= 0) or (w0 <= 0 and w1 <= 0 and w2 <= 0):
                        z = (w0 * pa[2] + w1 * pb[2] + w2 * pc[2]) / area
                        index = py * size + px
                        if z < depth[index]:
                            depth[index] = z
                            target = ((oy + py) * width + ox + px) * 3
                            pixels[target:target + 3] = color


def render_png(path, meshes, size, up, mode, cull):
    views = ((35, 25), (215, 25))
    width = size * len(views)
    pixels = bytearray([40, 44, 52] * (width * size))
    for index, (yaw, pitch) in enumerate(views):
        render_tile(pixels, width, index * size, 0, size, meshes, up, yaw, pitch, mode, cull)
    write_png(path, width, size, pixels)


def render_sheet(path, entries, tile, columns, up, mode, cull):
    rows = (len(entries) + columns - 1) // columns
    width = tile * columns
    height = tile * rows
    pixels = bytearray([40, 44, 52] * (width * height))
    for index, meshes in enumerate(entries):
        render_tile(pixels, width, (index % columns) * tile, (index // columns) * tile, tile, meshes, up, 35, 25, mode,
                    cull)
    write_png(path, width, height, pixels)


def scene_meshes(submeshes, lod):
    return [(submesh['vertices'], submesh['triangles']) for submesh in submeshes
            if lod is None or submesh['material']['lLODControl'] & (1 << lod)]


def dump(args):
    prm = load_prm(args.prm)
    records, other = classify(prm)
    roots = find_roots(records)
    if args.prims:
        roots = [int(text, 0) for text in args.prims]
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    stats = new_stats()
    summary = {'file': args.prm, 'handles': len(prm['handles']), 'prims': []}
    sheet = []
    for root in roots:
        submeshes, skipped, failed = decode_prim(prm, records, root, stats)
        if failed or not submeshes:
            continue
        entry = {'handle': root, 'type': TYPE_NAMES.get(submeshes[0]['material']['lType']),
                 'subprims': [submesh_summary(submesh) for submesh in submeshes], 'skipped': skipped}
        entry['vertices'] = sum(s['vertices'] for s in entry['subprims'])
        entry['triangles'] = sum(s['triangles'] for s in entry['subprims'])
        entry['texture_ids'] = sorted({s['material']['lTextureId'] for s in entry['subprims']})
        summary['prims'].append(entry)
        if args.obj:
            write_obj(out / ('prim_%05d.obj' % root), submeshes)
        if args.png:
            render_png(out / ('prim_%05d.png' % root), scene_meshes(submeshes, args.lod), args.size, args.up, args.mode,
                       args.cull)
        if args.sheet:
            sheet.append(scene_meshes(submeshes, args.lod))
    if args.sheet and sheet:
        for page in range(0, len(sheet), args.columns * args.columns):
            render_sheet(out / ('sheet_%03d.png' % (page // (args.columns * args.columns))),
                         sheet[page:page + args.columns * args.columns], args.tile, args.columns, args.up, args.mode, args.cull)
    summary['not_decoded'] = Counter(TYPE_NAMES.get(kind['lType']) for kind in other.values())
    (out / 'summary.json').write_text(json.dumps(summary, indent=1))
    print('%d prims, %d submeshes written to %s' % (len(summary['prims']),
                                                     sum(len(p['subprims']) for p in summary['prims']), out))


def hashes(args):
    prm = load_prm(args.prm)
    records, other = classify(prm)
    stats = new_stats()
    for root in find_roots(records):
        submeshes, _, failed = decode_prim(prm, records, root, stats)
        if failed:
            print('%d fail %d' % (root, failed))
            continue
        for index, submesh in enumerate(submeshes):
            print('%d %d %d %d %d %016x' % (root, index, submesh['handle'], len(submesh['vertices']),
                                            3 * len(submesh['triangles']), submesh_hash(submesh)))


SHADOW_RECORD_SIZE = 0x60
SHADOW_INDEX_BITS = 0x7f
SHADOW_NO_KICK = 0x80


def shadow_unpack_bytes(command, elems):
    components = ((command >> 2) & 3) + 1
    width = command & 3
    size = 2 * elems if width == 3 else components * (4 >> width) * elems
    return (size + 3) & ~3


def decode_shadow_stream(data):
    position = 0
    batches = []
    batch = None
    while position + 4 <= len(data):
        code, = struct.unpack_from('<I', data, position)
        position += 4
        command = (code >> 24) & 0x7f
        address = code & 0x3ff
        if command in (0x00, 0x05):
            continue
        if command == 0x30:
            batch = {'row': struct.unpack_from('<3i', data, position), 'vertices': [], 'intensities': [], 'indices': []}
            batches.append(batch)
            position += 16
            continue
        if command == 0x14:
            continue
        if command & 0x60 != 0x60:
            raise ValueError('VIF code %08x' % code)
        elems = ((code >> 16) & 0xff) or 256
        size = shadow_unpack_bytes(command, elems)
        payload = data[position:position + size]
        position += size
        unpack = command & ~0x10
        if unpack == 0x64 and address == 0:
            batch['count'], batch['scale'] = struct.unpack_from('<If', payload)
        elif unpack == 0x62 and address == 2:
            batch['intensities'] = list(payload[:elems])
        elif unpack == 0x69 and address == 2:
            batch['vertices'] = [struct.unpack_from('<3h', payload, 6 * i) for i in range(elems)]
        elif unpack == 0x6e and address == 0x82:
            batch['indices'] = list(payload[:batch['count']])
    return batches


def shadow_triangles(batch, base):
    triangles = []
    indices = batch['indices']
    for k in range(2, len(indices)):
        if indices[k] & SHADOW_NO_KICK:
            continue
        a, b, c = (base + (indices[k - i] & SHADOW_INDEX_BITS) for i in (2, 1, 0))
        triangles.append((a, b, c) if k & 1 else (a, c, b))
    return triangles


def shadows(args):
    prm = load_prm(args.prm)
    data = prm['data']
    for handle, (offset, size, refs) in enumerate(prm['handles']):
        if not handle or not refs or size != SHADOW_RECORD_SIZE:
            continue
        header = record_header(prm, handle)
        if header is None or header['lType'] != PRIM_SHADOW_MESH:
            continue
        triangles_expected, = struct.unpack_from('<I', data, offset + 0x38)
        stream_size, stream = struct.unpack_from('<iI', data, offset + 0x58)
        stream_offset = handle_offset(prm, stream)
        value = 0xcbf29ce484222325
        triangles = []
        base = 0
        for batch in decode_shadow_stream(data[stream_offset:stream_offset + stream_size]):
            scale = f32(batch['scale'])
            for vertex, intensity in zip(batch['vertices'], batch['intensities']):
                position = [f32(f32(batch['row'][i] + vertex[i]) * scale) for i in range(3)]
                value = fnv1a(struct.pack('<3fB', *position, intensity), value)
            triangles += shadow_triangles(batch, base)
            base += len(batch['vertices'])
        for triangle in triangles:
            value = fnv1a(struct.pack('<3H', *triangle), value)
        print('%d %d %d %016x%s' % (handle, base, 3 * len(triangles), value, '' if len(triangles) == triangles_expected else ' FAIL'))


def survey(args):
    totals = Counter()
    prims = Counter()
    other_counts = Counter()
    problems = Counter()
    invalid = Counter()
    stats = new_stats()
    flags = Counter()
    temp = Counter()
    winding = Counter()
    normals = Counter()
    for path in args.prm:
        prm = load_prm(path)
        records, other = classify(prm)
        for handle in range(1, len(prm['handles'])):
            header = record_header(prm, handle)
            if header and header['lType'] in RECORD_SIZES and handle_size(prm, handle) == (RECORD_SIZES[header['lType']] + 15) & ~15 and handle not in records:
                record = read_record(prm, handle)
                reason = validate_strips(prm, record) if header['lType'] != PRIM_BONE_VARIANT else 'variant target invalid'
                invalid[(TYPE_NAMES[header['lType']], reason)] += 1
        for kind in other.values():
            other_counts[(TYPE_NAMES[kind['lType']], kind['lPackType'])] += 1
            if kind['lType'] == PRIM_SHADOW_MESH:
                totals['shadow_triangles'] += kind['triangles']
        roots = find_roots(records)
        totals['files'] += 1
        totals['roots'] += len(roots)
        for root in roots:
            submeshes, skipped, failed = decode_prim(prm, records, root, stats)
            if failed:
                totals['failed_roots'] += 1
                header = record_header(prm, failed)
                problems['chain member %s failed validation' % (TYPE_NAMES.get(header['lType']) if header else 'missing')] += 1
                continue
            for skip in skipped:
                if skip.get('chain_end'):
                    problems['chain ends at a link that is not a prim'] += 1
                else:
                    problems['sub-prim of type %s in a chain' % TYPE_NAMES[skip['lType']]] += 1
            for submesh in submeshes:
                material = submesh['material']
                record = submesh['mesh_record']
                prims[(TYPE_NAMES[material['lType']], material['lPackType'])] += 1
                totals['submeshes'] += 1
                totals['vertices'] += len(submesh['vertices'])
                totals['triangles'] += len(submesh['triangles'])
                totals['chunks'] += len(submesh['chunks'])
                totals['key_vertices'] += sum(len(k) for k in submesh['keys'])
                for name, bit in (('normals', FLAG_NORMALS), ('colors32', FLAG_COLORS), ('colors16', FLAG_COLORS16),
                                  ('bones', FLAG_BONES), ('rigid_bone', FLAG_RIGID_BONE), ('tangents', FLAG_TANGENTS),
                                  ('keys', FLAG_KEYS), ('variant', FLAG_VARIANT), ('uvs', FLAG_UVS),
                                  ('hidden', FLAG_HIDDEN)):
                    if submesh['flags'] & bit:
                        flags[name] += 1
                if submesh['flags'] & FLAG_COLORS16:
                    flags['colors32'] -= 1
                if record['lNrStrips'] < sum(c['m_lNrStrips'] for c in submesh['chunks']):
                    totals['partially_drawn'] += 1
                if record['lNrEntries'] != len(submesh['vertices']):
                    totals['entries_mismatch'] += 1
                draw = material['lDrawMode']
                if record['lTempHeader']:
                    plane = struct.unpack_from('<f', prm['data'], handle_offset(prm, record['lTempHeader']))[0]
                    temp['normal planes' if plane < 2.0 else 'header without planes'] += 1
                if draw & 0x40:
                    temp['angle blend (0x40)'] += 1
                if draw & 0x200000:
                    temp['wobble (0x200000)'] += 1
                lit = (draw & 0x80) and not (draw & 8)
                for problem in submesh['problems']:
                    problems[problem.split(' ', 2)[-1] if problem.startswith('chunk') else problem] += 1
                lengths = Counter()
                for vertex in submesh['vertices']:
                    length = math.sqrt(sum(x * x for x in vertex['raw_n']))
                    lengths['zero' if length == 0 else 'unit (55..71)' if 55 <= length <= 71 else 'other'] += 1
                for key, value in lengths.items():
                    normals[(TYPE_NAMES[material['lType']], 'lit' if lit else 'unlit', key)] += value
                agree, disagree, degenerate = winding_votes(submesh)
                group = TYPE_NAMES[material['lType']]
                winding[(group, 'agree')] += agree
                winding[(group, 'disagree')] += disagree
                winding[(group, 'degenerate')] += degenerate
                if agree + disagree:
                    share = agree / (agree + disagree)
                    winding[(group, 'meshes mostly agree' if share > 0.9 else 'meshes mostly disagree' if share < 0.1 else 'meshes mixed')] += 1
    report = {
        'totals': dict(totals),
        'decoded_subprims': {'%s/pack%d' % key: value for key, value in sorted(prims.items())},
        'not_decoded': {'%s/pack%d' % key: value for key, value in sorted(other_counts.items())},
        'invalid_records': {'%s: %s' % key: value for key, value in sorted(invalid.items(), key=str)},
        'flags': dict(flags),
        'temp_headers': dict(temp),
        'vertex_bits': dict(stats['vertex_bits']),
        'uv_bits': dict(stats['uv_bits']),
        'unpack_addresses': {'%s' % (key,): value for key, value in sorted(stats['addresses'].items(), key=str)},
        'weights': {'vertices by bone count': {str(k): v for k, v in stats['bone_counts'].items()},
                    'copies_same_position': stats['copies_same_position'],
                    'copies_other_position': stats['copies_other_position']},
        'key_streams': {'vertices,uvs,colors,colors16=%s' % (key,): value for key, value in sorted(stats['key_streams'].items())},
        'normals': {'%s/%s/%s' % key: value for key, value in sorted(normals.items())},
        'winding': {'%s/%s' % key: value for key, value in sorted(winding.items())},
        'problems': dict(problems),
    }
    text = json.dumps(report, indent=1)
    if args.json:
        Path(args.json).write_text(text)
    print(text)


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest='command', required=True)
    dumping = commands.add_parser('dump')
    dumping.add_argument('prm')
    dumping.add_argument('out')
    dumping.add_argument('--prims', nargs='*')
    dumping.add_argument('--obj', action='store_true')
    dumping.add_argument('--png', action='store_true')
    dumping.add_argument('--sheet', action='store_true')
    dumping.add_argument('--size', type=int, default=320)
    dumping.add_argument('--tile', type=int, default=128)
    dumping.add_argument('--columns', type=int, default=8)
    dumping.add_argument('--up', choices=('y', 'z'), default='y')
    dumping.add_argument('--mode', choices=('flat', 'normal'), default='flat')
    dumping.add_argument('--lod', type=int)
    dumping.add_argument('--cull', action='store_true')
    hashing = commands.add_parser('hashes')
    hashing.add_argument('prm')
    shadowing = commands.add_parser('shadows')
    shadowing.add_argument('prm')
    surveying = commands.add_parser('survey')
    surveying.add_argument('prm', nargs='+')
    surveying.add_argument('--json')
    args = parser.parse_args()
    if args.command == 'dump':
        dump(args)
    elif args.command == 'hashes':
        hashes(args)
    elif args.command == 'shadows':
        shadows(args)
    else:
        survey(args)


if __name__ == '__main__':
    main()
