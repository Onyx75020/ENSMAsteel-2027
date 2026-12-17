"""Faux esclave série : simule la carte base et la carte actionneurs mère.

Sert à tester robot_link sans le robot (session du 1er déc).
Usage : socat -d -d pty,raw,echo=0 pty,raw,echo=0   puis   python fake_slave.py /dev/pts/X
"""

import sys


def main(port: str) -> None:
    # TODO(1 déc) : décoder les trames, répondre Accepted puis Done, envoyer l'état à 50 Hz,
    # option pour simuler pertes, CRC faux, silence.
    raise NotImplementedError(port)


if __name__ == "__main__":
    main(sys.argv[1])
