import struct
from pathlib import Path
from collections.abc import Sequence

PROJECT_ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = PROJECT_ROOT / "data" / "input" / "phase_1"
DATA_DIR.mkdir(parents=True, exist_ok=True)

def write_matrix(filename: str, rows: int, cols: int, values: Sequence[float]) -> None:
    assert len(values) == rows * cols

    with open(DATA_DIR / filename, "wb") as f:
        f.write(struct.pack("<QQ", rows, cols))
        f.write(struct.pack(f"<{len(values)}d", *values))

def main() -> None:
    write_matrix("basic.bin", 2, 2, [1, 2, 3, 4])
    write_matrix("rectangular.bin", 2, 3, [1, 2, 3, 4, 5, 6])
    write_matrix("negative.bin", 2, 2, [-1.5, 2.75, 0, -4.25])
    write_matrix("single.bin", 1, 1, [3.14])
    write_matrix("zeros.bin", 2, 3, [0, 0, 0, 0, 0, 0])
    
    
if __name__ == "__main__":
    main()