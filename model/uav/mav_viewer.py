#!/usr/bin/env python3
"""Chapter 2 design project: draw the MAV at (position, Euler angles).

Geometry is built from the dimensions in Fig 2.13 (body frame: x nose,
y right wing, z belly).  Dimensions below are reasonable defaults; change
them freely.  Vertex numbers in comments are the book's 1-based numbering.

    python3 mav_viewer.py            # interactive animation
    python3 mav_viewer.py --png out  # dump frames to out/frame_XXX.png (headless)
"""
import argparse
import os
import numpy as np
from frames import R_b_to_v

# --- Fig 2.13 dimensions (meters) ---
fuse_l1, fuse_l2, fuse_l3 = 2.0, 1.0, 4.0
fuse_w, fuse_h = 1.0, 1.0
wing_l, wing_w = 1.0, 6.0
tailwing_l, tailwing_w = 1.0, 2.0
tail_h = 1.0

# Vertices in body frame (rows); index = book number - 1
POINTS = np.array([
    [fuse_l1, 0, 0],                                   # 1 nose
    [fuse_l2, fuse_w / 2, -fuse_h / 2],                # 2
    [fuse_l2, -fuse_w / 2, -fuse_h / 2],               # 3
    [fuse_l2, -fuse_w / 2, fuse_h / 2],                # 4
    [fuse_l2, fuse_w / 2, fuse_h / 2],                 # 5
    [-fuse_l3, 0, 0],                                  # 6 tail tip
    [0, wing_w / 2, 0],                                # 7 wing leading edge, right
    [-wing_l, wing_w / 2, 0],                          # 8 wing trailing edge, right
    [-wing_l, -wing_w / 2, 0],                         # 9
    [0, -wing_w / 2, 0],                               # 10
    [-(fuse_l3 - tailwing_l), tailwing_w / 2, 0],      # 11
    [-fuse_l3, tailwing_w / 2, 0],                     # 12
    [-fuse_l3, -tailwing_w / 2, 0],                    # 13
    [-(fuse_l3 - tailwing_l), -tailwing_w / 2, 0],     # 14
    [-(fuse_l3 - tailwing_l), 0, 0],                   # 15 rudder base
    [-fuse_l3, 0, -tail_h],                            # 16 rudder top
])

# Triangles (0-based indices into POINTS)
FACES = [
    [0, 1, 2], [0, 2, 3], [0, 3, 4], [0, 4, 1],        # nose cone
    [1, 2, 5], [2, 3, 5], [3, 4, 5], [4, 1, 5],        # fuselage taper
    [6, 7, 8], [6, 8, 9],                              # wing
    [10, 11, 12], [10, 12, 13],                        # horizontal tail
    [5, 14, 15],                                       # vertical tail
]
COLORS = (["tab:red"] * 4 + ["tab:green"] * 4 + ["tab:blue"] * 2 +
          ["tab:orange"] * 2 + ["tab:purple"])

# NED -> plotting frame (x=East, y=North, z=Up) so "up" looks up on screen
NED_TO_PLOT = np.array([[0, 1, 0], [1, 0, 0], [0, 0, -1]], float)


def mav_world_points(pn, pe, pd, phi, theta, psi):
    """Body-frame vertices -> inertial NED -> plotting coordinates."""
    ned = (R_b_to_v(phi, theta, psi) @ POINTS.T).T + np.array([pn, pe, pd])
    return (NED_TO_PLOT @ ned.T).T


def make_polys(pn, pe, pd, phi, theta, psi):
    P = mav_world_points(pn, pe, pd, phi, theta, psi)
    return [P[f] for f in FACES]


def scripted_motion(n=400):
    """Exercise yaw, pitch, roll one at a time, then translate. Yields (pn,pe,pd,phi,theta,psi)."""
    k = n // 4
    z = np.zeros
    seg = []
    t = np.linspace(0, 1, k)
    seg.append(np.c_[z(k), z(k), z(k), z(k), z(k), 2 * np.pi * t])          # yaw
    seg.append(np.c_[z(k), z(k), z(k), z(k), 0.7 * np.sin(2 * np.pi * t), z(k)])  # pitch
    seg.append(np.c_[z(k), z(k), z(k), 0.9 * np.sin(2 * np.pi * t), z(k), z(k)])  # roll
    seg.append(np.c_[10 * t, 5 * t, -4 * t, 0.3 * np.sin(4 * np.pi * t),
                     0.2 * t, np.pi / 4 * t])                               # translate
    return np.vstack(seg)


def main():
    import matplotlib
    ap = argparse.ArgumentParser()
    ap.add_argument("--png", help="directory to dump frames (headless)")
    ap.add_argument("--every", type=int, default=25, help="with --png, save every Nth frame")
    args = ap.parse_args()
    if args.png:
        matplotlib.use("Agg")
        os.makedirs(args.png, exist_ok=True)
    import matplotlib.pyplot as plt
    from mpl_toolkits.mplot3d.art3d import Poly3DCollection

    traj = scripted_motion()
    fig = plt.figure()
    ax = fig.add_subplot(111, projection="3d")
    lim = 12
    ax.set_xlim(-lim, lim); ax.set_ylim(-lim, lim); ax.set_zlim(-lim, lim)
    ax.set_xlabel("East"); ax.set_ylabel("North"); ax.set_zlabel("Up")
    ax.set_box_aspect((1, 1, 1))
    coll = Poly3DCollection(make_polys(*traj[0]), facecolors=COLORS, edgecolors="k", alpha=0.9)
    ax.add_collection3d(coll)

    for i, state in enumerate(traj):
        coll.set_verts(make_polys(*state))
        if args.png:
            if i % args.every == 0:
                fig.savefig(f"{args.png}/frame_{i:03d}.png", dpi=70)
        else:
            plt.pause(0.01)
    if not args.png:
        plt.show()


if __name__ == "__main__":
    main()
