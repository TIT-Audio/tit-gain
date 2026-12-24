#pragma once
// TIT GAIN: nucleo sin JUCE (se puede probar fuera del plugin).
// Orden: invertir fase -> intercambiar L/R -> mono -> balance -> ganancia -> escucha (solo Mid / Side / L / R).
#include <cmath>
#include <algorithm>
#include <utility>

namespace titgain
{
enum Listen { ListenOff = 0, ListenMid, ListenSide, ListenLeft, ListenRight };

constexpr float kMinDb = -96.f, kMaxDb = 24.f;

struct Params
{
    float gainDb = 0.f;        // -96 (silencio) .. +24
    bool  invL = false, invR = false, swap = false, mono = false;
    float balance = 0.f;       // -100 (todo a la izquierda) .. +100 (todo a la derecha), en %
    int   listen = ListenOff;
};

inline float gainToLin (float db) { return db <= kMinDb + 1.0e-4f ? 0.f : std::pow (10.f, db / 20.f); }

// balance: se baja el lado contrario, de forma lineal, hasta silencio en +-100 %; en 0 no cambia nada
inline void balanceGains (float balancePct, float& gl, float& gr)
{
    const float b = std::clamp (balancePct, -100.f, 100.f) / 100.f;
    gl = b > 0.f ? 1.f - b : 1.f; gr = b < 0.f ? 1.f + b : 1.f;
}

// suavizado hacia el valor objetivo; al llegar muy cerca se pega EXACTO al objetivo, asi con todo en neutro la ganancia es exactamente 1
inline void approach (float& s, float target, float k)
{
    const float n = s + (target - s) * k;
    s = (n == s || std::abs (target - n) < 1.0e-6f) ? target : n;   // si el paso ya no cabe en un float, se pega al objetivo
}

// procesa un par de muestras con las ganancias ya suavizadas (gl, gr = balance; g = ganancia)
inline void frame (float& L, float& R, const Params& p, float gl, float gr, float g)
{
    if (p.invL) L = -L;
    if (p.invR) R = -R;
    if (p.swap) std::swap (L, R);
    if (p.mono) { const float m = 0.5f * (L + R); L = R = m; }
    L *= gl * g; R *= gr * g;
    switch (p.listen)
    {
        case ListenMid:   { const float m = 0.5f * (L + R); L = R = m; break; }
        case ListenSide:  { const float s = 0.5f * (L - R); L = R = s; break; }
        case ListenLeft:  R = L; break;
        case ListenRight: L = R; break;
        default: break;
    }
}
}
