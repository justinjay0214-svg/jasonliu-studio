"""Demonstrate the R10 finish pass on the published skyline still."""
import ctypes as ct
from pathlib import Path
import subprocess

here = Path(__file__).resolve().parent
src = here.parent / "previews" / "bridge.jpg"
raw = subprocess.check_output([
    "ffmpeg", "-v", "error", "-i", str(src), "-vf", "scale=1920:1080",
    "-frames:v", "1", "-pix_fmt", "bgr48le", "-f", "rawvideo", "-"
])
pixels = (ct.c_uint16 * (1920 * 1080 * 3)).from_buffer_copy(raw)
grade = ct.CDLL(str(here / "release.so")).release10
grade.argtypes = [ct.POINTER(ct.c_uint16), ct.c_int]
grade.restype = None
grade(pixels, 1800)
subprocess.run([
    "ffmpeg", "-v", "error", "-n", "-f", "rawvideo", "-pix_fmt", "bgr48le",
    "-s", "1920x1080", "-i", "-", "-frames:v", "1", "graded.png"
], input=bytes(pixels), check=True)
