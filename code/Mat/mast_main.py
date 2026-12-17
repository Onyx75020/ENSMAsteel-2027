"""Boucle du mât : capture -> détection -> envoi UDP au Jetson. Ne décide rien."""

import json
import socket
import sys
import time

import yaml
from camera_lib import Camera
from vision_lib import Vision


def to_packet(frame_id: int, t_capture: float, mapping_ok: bool, detections: list) -> bytes:
    # TODO(22 déc) : figer le format avec vision_link (Jetson).
    return json.dumps({
        "frame_id": frame_id,
        "t_capture": t_capture,
        "mapping_ok": mapping_ok,
        "detections": [d.__dict__ for d in detections],
    }).encode()


def main(config_path: str) -> None:
    with open(config_path) as f:
        cfg = yaml.safe_load(f)

    camera = Camera(cfg["camera"])
    vision = Vision(cfg["aruco"], cfg["camera"]["calibration_path"])
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    target = (cfg["network"]["jetson_ip"], cfg["network"]["jetson_port"])
    period = 1.0 / cfg["network"]["rate_hz"]

    camera.start()
    frame_id = 0
    try:
        while True:
            t0 = time.time()
            frame, t_capture = camera.latest()
            if frame is not None:
                mapping_ok, detections = vision.process(frame)
                frame_id += 1
                sock.sendto(to_packet(frame_id, t_capture, mapping_ok, detections), target)
            time.sleep(max(0.0, period - (time.time() - t0)))
    finally:
        camera.stop()


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "config.yaml")
