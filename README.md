| TERMINAL | SCR 1   | SCR 2   |
| -------- | ------- | ------- |
| GND      | GND     | GND     |
| VCC      | 3V3     | 3V3     |
| SCL      | GPIO 12 | GPIO 12 |
| SDA      | GPIO 11 | GPIO 11 |
| RST      | GPIO 8  | GPIO 8  |
| DC       | GPIO 9  | GPIO 9  |
| CS       | GPIO 10 | GPIO 14 |
| BL       | 3V3     | 3V3     |

command to convert image to bitmap (.h file):
`img2rgb565 input output` stored in `~/.config/fish/functions/img2rgb565.fish`

```sh
function img2rgb565 --description 'Convierte una imagen a un .h RGB565 (320x240) para la pantalla ST7789'
    if test (count $argv) -ne 2
        echo "Uso: img2rgb565 <imagen> <directorio_salida>" >&2
        return 1
    end

    set -l entrada $argv[1]
    set -l salida $argv[2]
    set -l ancho 320
    set -l alto 240

    if not test -f "$entrada"
        echo "No existe la imagen: $entrada" >&2
        return 1
    end

    # ImageMagick 7 usa "magick"; la versión 6 usa "convert"
    set -l im
    if command -q magick
        set im magick
    else if command -q convert
        set im convert
    else
        echo "Falta ImageMagick (sudo pacman -S imagemagick)" >&2
        return 1
    end

    # Nombre en C: sin extensión, solo letras, números y _, sin empezar por número
    set -l nombre (string replace -r '\.[^.]*$' '' -- (basename "$entrada"))
    set nombre (string lower (string replace -ra '[^A-Za-z0-9_]' '_' -- $nombre))
    if string match -rq '^[0-9]' -- $nombre
        set nombre img_$nombre
    end
    set -l mayus (string upper $nombre)

    mkdir -p "$salida"; or return 1
    set -l archivo "$salida/$nombre.h"
    set -l tmp (mktemp)

    $im "$entrada" -resize {$ancho}x{$alto}^ -gravity center -extent {$ancho}x{$alto} \
        -fx "(floor(r*31+0.5)*2048+floor(g*63+0.5)*32+floor(b*31+0.5))/65535" \
        -depth 16 -endian LSB gray:$tmp
    or begin
        echo "Falló la conversión con ImageMagick" >&2
        rm -f $tmp
        return 1
    end

    begin
        echo '#pragma once'
        echo '#include <Arduino.h>'
        echo
        printf '#define %s_W %s\n' $mayus $ancho
        printf '#define %s_H %s\n' $mayus $alto
        echo
        printf 'const uint16_t %s[] PROGMEM = {\n' $nombre
        od -An -v -tx2 -w32 $tmp | sed 's/ \([0-9a-f]\{4\}\)/0x\1,/g'
        echo '};'
    end > "$archivo"

    rm -f $tmp
    echo "Listo: $archivo  (usa $nombre, "$mayus"_W y "$mayus"_H)"
end
```

### Si luego quieres cambiar de imagen (expresiones)

Para alternar entre varias en tiempo de ejecución, puedes guardar los punteros en un arreglo y elegir por índice, por ejemplo con el valor que llegue por BLE:

```ino
const uint16_t *ojosIzq[] = { ojo_izq_neutral, ojo_izq_feliz };
const uint16_t *ojosDer[] = { ojo_der_neutral, ojo_der_feliz };

void mostrar(int i) {
  izq.drawRGBBitmap(0, 0, (uint16_t *)ojosIzq[i], 320, 240);
  der.drawRGBBitmap(0, 0, (uint16_t *)ojosDer[i], 320, 240);
}
```

Esto conecta con la característica BLE de expresión que armamos antes: el valor recibido sería el índice. Cuando tengas más de unas pocas expresiones, conviene pasar las imágenes a archivos en LittleFS en lugar de .h, porque cada expresión cuesta unos 300 KB entre las dos pantallas.
