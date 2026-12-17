"""Capture en continu dans un thread, garde la dernière image horodatée."""

import threading
import time


class Camera:
    def __init__(self, cfg: dict) -> None:
        self.cfg = cfg
        self._lock = threading.Lock()
        self._frame = None
        self._t_capture = 0.0
        self._running = False
        self._thread: threading.Thread | None = None

    def start(self) -> int:
        # TODO(8 déc) : ouvrir la caméra (picamera2), lancer _loop dans un thread.
        return 1

    def stop(self) -> None:
        # TODO(8 déc)
        self._running = False

    def latest(self):
        """Retourne (image, t_capture) de la dernière capture."""
        with self._lock:
            return self._frame, self._t_capture

    def _loop(self) -> None:
        # TODO(8 déc) : capturer, horodater avec time.time() (horloge synchronisée par chrony).
        while self._running:
            time.sleep(0.001)
