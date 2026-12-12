"""Build the portfolio stills and 33-second preview from the final 1080p MP4."""
import argparse
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parent.parent
FF = ["ffmpeg", "-v", "error", "-nostdin", "-y"]

def build(source):
    for folder in ["previews", "film"]:
        (ROOT / folder).mkdir(exist_ok=True)
    for name, frames, width in [
        ("story", [32, 101, 268, 620], 405),
        ("reveal", [156, 260, 766], 405),
        ("cover", [32], 1080),
    ]:
        select = "+".join(f"eq(n\\,{n})" for n in frames)
        filters = f"select={select},scale={width}:-1:flags=lanczos,tile={len(frames)}x1:padding=3:color=0x121922"
        subprocess.run(FF + ["-i", source, "-vf", filters, "-frames:v", "1", "-q:v", "2",
                             ROOT / "previews" / f"{name}.jpg"], check=True)
    subprocess.run(FF + ["-i", source, "-vf", "scale=540:960:flags=lanczos", "-c:v", "libx264",
                         "-preset", "slow", "-crf", "24", "-threads", "8", "-pix_fmt", "yuv420p",
                         "-c:a", "aac", "-b:a", "128k", "-movflags", "+faststart",
                         ROOT / "film/the-butterfly-dream.mp4"], check=True)

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    build(parser.parse_args().source)
