"""Small readers for the files of the collections, keeping the coefficients (used by the regression tests)."""
from __future__ import annotations

from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COLLECTIONS = ROOT / "robust" / "collection"


class Mps:
    def __init__(self, path: Path):
        self.obj: dict[str, float] = {}
        self.rows: dict[str, str] = {}                      # constraint -> 'L', 'G', 'E'
        self.coef: dict[str, dict[str, float]] = defaultdict(dict)  # constraint -> variable -> coefficient
        self.rhs: dict[str, float] = {}
        self.lb: dict[str, float] = {}
        self.ub: dict[str, float] = {}
        self.integer: set[str] = set()
        objective = None
        section = None
        integer = False
        for line in path.read_text().splitlines():
            if not line.strip():
                continue
            if not line[0].isspace():
                section = line.split()[0]
                continue
            tokens = line.split()
            if section == "ROWS":
                if tokens[0] == "N":
                    objective = tokens[1]
                else:
                    self.rows[tokens[1]] = tokens[0]
            elif section == "COLUMNS":
                if "'MARKER'" in tokens:
                    integer = "'INTORG'" in tokens
                    continue
                var = tokens[0]
                self.lb.setdefault(var, 0.)
                self.ub.setdefault(var, float("inf"))
                if integer:
                    self.integer.add(var)
                for row, value in zip(tokens[1::2], tokens[2::2]):
                    if row == objective:
                        self.obj[var] = float(value)
                    else:
                        self.coef[row][var] = float(value)
            elif section == "RHS":
                for row, value in zip(tokens[1::2], tokens[2::2]):
                    self.rhs[row] = float(value)
            elif section == "BOUNDS":
                kind, var = tokens[0], tokens[2]
                value = float(tokens[3]) if len(tokens) > 3 else None
                if kind in ("LO", "LI"):
                    self.lb[var] = value
                elif kind in ("UP", "UI"):
                    self.ub[var] = value
                elif kind == "FX":
                    self.lb[var] = self.ub[var] = value
                elif kind == "FR":
                    self.lb[var], self.ub[var] = float("-inf"), float("inf")
                elif kind == "MI":
                    self.lb[var] = float("-inf")
                elif kind == "BV":
                    self.lb[var], self.ub[var] = 0., 1.
                    self.integer.add(var)


class Par:
    def __init__(self, path: Path):
        self.rhs: dict[str, dict[str, float]] = defaultdict(dict)               # constraint -> parameter -> coefficient
        self.obj: dict[str, dict[str, float]] = defaultdict(dict)               # variable -> parameter -> coefficient
        self.mat: dict[tuple[str, str], dict[str, float]] = defaultdict(dict)   # (constraint, variable) -> parameter -> coefficient
        section = None
        for line in path.read_text().splitlines():
            line = line.strip()
            if not line:
                continue
            if line.startswith("@"):
                section = line[1:]
                continue
            tokens = line.split()
            if section == "RHS":
                self.rhs[tokens[0]][tokens[1]] = float(tokens[2])
            elif section == "OBJ":
                self.obj[tokens[0]][tokens[1]] = float(tokens[2])
            elif section == "MAT":
                self.mat[(tokens[0], tokens[1])][tokens[2]] = float(tokens[3])


def read_aux(path: Path) -> tuple[set[str], set[str]]:
    """Second-stage variables and constraints."""
    variables, constraints, section = set(), set(), None
    for line in path.read_text().splitlines():
        line = line.strip()
        if not line:
            continue
        if line.startswith("@"):
            section = line
            continue
        if section == "@VARSBEGIN":
            variables.add(line.split()[0])
        elif section == "@CONSTRSBEGIN":
            constraints.add(line.split()[0])
    return variables, constraints
