"""Chapter 11 path manager: turns a waypoint list into the line/orbit the path follower tracks.

  * `LineManager`   - Algorithm 8, half-plane switching between straight segments
  * `FilletManager` - Algorithm 9, straight segments joined by fillet orbits of radius R

Waypoints are NED rows (n, e, d). Like the book, the index stops at N-1 (the last segment is
followed indefinitely). The output dict uses the controller's path_* input names.
"""
import numpy as np


def _unit(v):
    return v / np.linalg.norm(v)


def in_half_plane(p, r, n):
    """H(r, n) = {p : (p - r)^T n >= 0}."""
    return float(np.dot(p - r, n)) >= 0.0


def line_path(r, q):
    return dict(path_type=0.0, path_r_n=r[0], path_r_e=r[1], path_r_d=r[2],
                path_q_n=q[0], path_q_e=q[1], path_q_d=q[2])


def orbit_path(c, rho, lam):
    return dict(path_type=1.0, path_c_n=c[0], path_c_e=c[1], path_c_d=c[2],
                path_rho=rho, path_lambda=lam)


class LineManager:
    """Algorithm 8."""

    def __init__(self, waypoints):
        self.W = np.asarray(waypoints, float)
        assert len(self.W) >= 3
        self.i = 1                       # book's i = 2 (1-based)

    def update(self, p):
        W, i = self.W, self.i
        r = W[i - 1]
        q_prev = _unit(W[i] - W[i - 1])
        if i + 1 < len(W):
            q_i = _unit(W[i + 1] - W[i])
            n_i = _unit(q_prev + q_i)
            if in_half_plane(p, W[i], n_i):
                self.i = i + 1
        return line_path(r, q_prev)


class FilletManager:
    """Algorithm 9."""

    def __init__(self, waypoints, R):
        self.W = np.asarray(waypoints, float)
        assert len(self.W) >= 3
        self.R = float(R)
        self.i, self.state = 1, 1

    def update(self, p):
        W, i, R = self.W, self.i, self.R
        q_prev = _unit(W[i] - W[i - 1])
        if i + 1 >= len(W):              # past the last corner: keep the last segment
            return line_path(W[i - 1], q_prev)
        q_i = _unit(W[i + 1] - W[i])
        varrho = np.arccos(np.clip(-q_prev @ q_i, -1.0, 1.0))
        if self.state == 1:
            out = line_path(W[i - 1], q_prev)
            z = W[i] - (R / np.tan(varrho / 2)) * q_prev
            if in_half_plane(p, z, q_prev):
                self.state = 2
            return out
        c = W[i] - (R / np.sin(varrho / 2)) * _unit(q_prev - q_i)
        lam = np.sign(q_prev[0] * q_i[1] - q_prev[1] * q_i[0])
        out = orbit_path(c, R, lam)
        z = W[i] + (R / np.tan(varrho / 2)) * q_i
        if in_half_plane(p, z, q_i):
            self.i, self.state = i + 1, 1
        return out
