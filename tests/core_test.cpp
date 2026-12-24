#include "../Source/TitGainCore.h"
#include <cstdio>
using namespace titgain;
static int fails = 0;
static void chk (const char* n, float got, float want, float tol = 1e-5f) { const bool ok = std::abs (got - want) <= tol; if (! ok) ++fails; std::printf ("%s %-40s got %.5f want %.5f\n", ok ? "ok  " : "FAIL", n, got, want); }
int main()
{
    Params p; float L = 0.5f, R = -0.25f, gl, gr; balanceGains (0.f, gl, gr);
    frame (L, R, p, gl, gr, 1.f); chk ("neutro L", L, 0.5f); chk ("neutro R", R, -0.25f);
    chk ("0 dB", gainToLin (0.f), 1.f); chk ("+6 dB", gainToLin (6.f), 1.99526f, 1e-4f); chk ("-6.44 dB", gainToLin (-6.44f), 0.47643f, 1e-4f); chk ("-96 = silencio", gainToLin (-96.f), 0.f);
    p = Params(); p.invL = true; L = 0.5f; R = 0.5f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("invertir L", L, -0.5f); chk ("R igual", R, 0.5f);
    p = Params(); p.invR = true; L = 0.5f; R = 0.5f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("invertir R", R, -0.5f);
    p = Params(); p.swap = true; L = 0.8f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("swap L", L, 0.2f); chk ("swap R", R, 0.8f);
    p = Params(); p.mono = true; L = 0.8f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("mono L", L, 0.5f); chk ("mono R", R, 0.5f);
    balanceGains (50.f, gl, gr); chk ("balance +50 L", gl, 0.5f); chk ("balance +50 R", gr, 1.f); balanceGains (-100.f, gl, gr); chk ("balance -100 L", gl, 1.f); chk ("balance -100 R", gr, 0.f);
    p = Params(); L = 0.6f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 2.f); chk ("ganancia x2 L", L, 1.2f); chk ("ganancia x2 R", R, 0.4f);
    p = Params(); p.listen = ListenMid; L = 0.6f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("escucha Mid L", L, 0.4f); chk ("escucha Mid R", R, 0.4f);
    p.listen = ListenSide; L = 0.6f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("escucha Side L", L, 0.2f); chk ("escucha Side R", R, 0.2f);
    p.listen = ListenSide; L = 0.5f; R = 0.5f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("Side de un mono = 0", L, 0.f);
    p.listen = ListenLeft; L = 0.6f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("escucha L: L", L, 0.6f); chk ("escucha L: R", R, 0.6f);
    p.listen = ListenRight; L = 0.6f; R = 0.2f; frame (L, R, p, 1.f, 1.f, 1.f); chk ("escucha R: L", L, 0.2f); chk ("escucha R: R", R, 0.2f);
    std::printf (fails ? "\n%d FALLOS\n" : "\ntodo bien\n", fails); return fails != 0;
}
