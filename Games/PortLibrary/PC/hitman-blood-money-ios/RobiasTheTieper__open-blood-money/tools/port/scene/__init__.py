"""Readers and writers for the files of a scene archive (SCENES/<mission>/<scene>.ZIP).

Each module handles one member type and can rewrite what it reads byte for byte;
docs/internals/formats/scene.md is the overview and docs/internals/formats/<type>.md the details.
roundtrip.py checks every module against the scenes on the disc.
"""
