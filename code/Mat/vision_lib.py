"""ArUco -> positions en mm dans le repère table."""

from dataclasses import dataclass


@dataclass
class Detection:
    kind: str          # "our_robot" | "opponent" | "stone"
    aruco_id: int
    x_mm: float
    y_mm: float
    theta_rad: float
    confidence: float


class TableMapper:
    """Homographie pixels -> mm, à partir des 4 tags de table, avec correction de hauteur."""

    def __init__(self, cfg: dict) -> None:
        self.cfg = cfg
        self.homography = None
        self.ok = False

    def update(self, corners_by_id: dict) -> bool:
        # TODO(15 déc)
        return False

    def pixel_to_table(self, u: float, v: float, height_mm: float) -> tuple[float, float] | None:
        # TODO(15 déc)
        return None


class Vision:
    def __init__(self, cfg: dict, calibration_path: str) -> None:
        self.cfg = cfg
        self.mapper = TableMapper(cfg)
        # TODO(8 déc) : charger la calibration (matrice caméra + distorsion).

    def process(self, frame) -> tuple[bool, list[Detection]]:
        """Retourne (mapping_ok, détections)."""
        # TODO(15 déc) : détecter, corriger la distorsion des coins, mapper, classer.
        return False, []
