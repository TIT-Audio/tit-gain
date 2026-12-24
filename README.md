# TIT GAIN

A free, open-source gain utility plugin (VST3 on Windows, Mac and Linux, AU on Mac) from TIT Audio. / Un plugin de utilidad de ganancia gratuito y de código abierto (VST3 en Windows, Mac y Linux; AU en Mac) de TIT Audio.

| Control | What it does / Qué hace |
|---|---|
| **IN / OUT meters** | Peak level before and after the gain, to set levels around another plugin. They only measure. / Nivel de pico antes y después de la ganancia, para ajustar niveles alrededor de otro plugin. Solo miden. |
| **GAIN** | −∞ (−96 dB) to +24 dB. Click the value box and type it: `+5.23`, `-6.44`, `5,23` or `-inf`, then Enter. Double-click the knob for 0 dB. / De −∞ (−96 dB) a +24 dB. Haz clic en el cuadro del valor y escribe: `+5.23`, `-6.44`, `5,23` o `-inf`, y Intro. Doble clic en el mando para 0 dB. |
| **BALANCE** | −100 % (only left) to +100 % (only right). It lowers the opposite channel, 0 % changes nothing. You can type `-30`, `l30` or `r10`. / De −100 % (solo izquierda) a +100 % (solo derecha). Baja el canal contrario; en 0 % no cambia nada. Se puede escribir `-30`, `l30` o `r10`. |
| **Ø L / Ø R** | Phase invert for each channel. / Inversión de fase de cada canal. |
| **SWAP L/R** | Swaps the two channels. / Intercambia los dos canales. |
| **MONO** | Sums both channels to mono. / Suma los dos canales en mono. |
| **LISTEN: MID / SIDE / L / R** | Monitor only: hear just the mid (L+R), the side (L−R), the left or the right channel. One at a time; click the lit one to turn it off. It is saved with the project like any other control, so turn it off before you bounce. / Solo para escuchar: oír solo el centro (L+R), el lateral (L−R), el canal izquierdo o el derecho. Uno a la vez; pulsa el encendido para apagarlo. Se guarda con el proyecto como cualquier otro mando, así que apágalo antes de exportar. |

Processing order / Orden de proceso: phase invert → swap → mono → balance → gain → listen.

Fully transparent: linear, no colour, no saturation, no filtering. With everything at neutral (0 dB, balance 0, switches off, Listen off) the signal comes out bit-for-bit identical, also after moving the controls and putting them back. / Totalmente transparente: lineal, sin color, sin saturación y sin filtros. Con todo en neutro (0 dB, balance 0, interruptores apagados y Listen apagado) la señal sale idéntica bit a bit, también después de mover los mandos y devolverlos.

The window can be resized and the background is never stretched. / La ventana se puede redimensionar y el fondo nunca se deforma.

Free and open source (AGPLv3). Tested on Windows only; the Mac and Linux builds come from GitHub and are untested. / Gratis y de código abierto (AGPLv3). Probado solo en Windows; los builds de Mac y Linux salen de GitHub y no están probados.
