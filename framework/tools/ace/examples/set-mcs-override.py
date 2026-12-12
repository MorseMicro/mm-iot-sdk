#!/usr/bin/env python3
#
# Copyright 2021-2023 Morse Micro
#
# SPDX-License-Identifier: Apache-2.0
#
"""
Emmet/Ace set mcs override example
"""

import argparse
import os
import sys

import morse_common

# Because this script is in the examples subdirectory we need to put the parent directory into
# the Python path so that Python can find acelib. (This is not necessary when acelib is already
# in the Python path.)
sys.path.append(os.path.dirname(os.path.dirname(os.path.realpath(__file__))))
from acelib import DutIf  # noqa: E402

DEFAULT_GDB_PORT = 3333
DEFAULT_TCL_PORT = 6666


def _main():
    parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter,
                                     description=__doc__)
    parser.add_argument("-v", "--verbose", action="count", default=0,
                        help="Increase verbosity of log messages (repeat for increased verbosity)")
    parser.add_argument("-H", "--debug-host", required=True,
                        help="Hostname of machine on which OpenOCD is running")
    parser.add_argument("-g", "--gdb-port", default=DEFAULT_GDB_PORT, type=int,
                        help="GDB port to use")
    parser.add_argument("-t", "--tcl-port", default=DEFAULT_TCL_PORT, type=int,
                        help="OpenOCD TCL port to use")
    parser.add_argument("mcs_rate",
                        help="selects mcs mode(0~9) or type (auto) for auto rate control")
    parser.add_argument("-b", "--bandwidth", type=int, default=0, choices=[0, 1, 2, 4, 8],
                        help="TX bandwidth override in MHz (0 for no override)")

    args = parser.parse_args()

    morse_common.configure_logging(args.verbose)

    dutif = DutIf(debug_host=args.debug_host, gdb_port=args.gdb_port, tcl_port=args.tcl_port)

    if args.mcs_rate == "auto":
        dutif.exec("wlan/set_mcs_override", mcs=-1, bandwidth=args.bandwidth)
        print("MCS set to auto")
    else:
        mcs = int(args.mcs_rate)
        dutif.exec("wlan/set_mcs_override", mcs=mcs, bandwidth=args.bandwidth)
        print(f"MCS set to {mcs}")
    if args.bandwidth:
        print(f"Bandwidth set to {args.bandwidth} MHz")


if __name__ == "__main__":
    _main()
