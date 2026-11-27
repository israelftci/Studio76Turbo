# Studio 76 Turbo

Compresor de ataque rápido con liberación dependiente del programa. Está pensado para
controlar picos y dar carácter: cuando la señal es más exigente, la liberación se acomoda
sola en lugar de quedarse fija. Tiene mezcla en paralelo, escucha de la reducción de ganancia
y control de nivel de salida para compensar.

Trabaja en estéreo, sin interfaz propia: usa la ventana genérica del host, así que los
controles aparecen con nombre y valor como cualquier otro parámetro.

![Studio 76 Turbo abierto en Ardour](recursos/Studio76Turbo.png)

Autoría:

- Creado por Israel Torres para Aliento Studio.
- Contacto: alientostd@gmail.com
- Sitio: https://alientostudio.com
- Versión: 1.0.0
- Formatos: VST3 y CLAP en Linux, Windows y macOS. Audio Unit en macOS.

## Los controles

- **Threshold (dB)**: nivel en el que empieza a comprimir, de menos 60 a 0 dB.
- **Ratio**: cuatro pasos fijos de relación, de 4 a 1, 8 a 1, 12 a 1 y 20 a 1. El último
  paso del control junta todo el ratio disponible y usa el comportamiento más agresivo.
- **Attack (uS)**: tiempo de ataque en microsegundos, de 20 a 2000.
- **Release (mS)**: tiempo de liberación en milisegundos, de 20 a 1000. El valor real se
  acomoda según la señal.
- **Mix (%)**: mezcla entre la señal sin procesar y la comprimida, de 0 a 100.
- **Listen**: al encenderlo se escucha lo que el compresor está quitando, útil para ajustar
  el umbral. Va de apagado a encendido.
- **Gain (dB)**: nivel de salida, de menos 20 a más 24 decibelios.

El valor por omisión deja Ratio en el primer paso, Attack en 20 microsegundos, Release en
250 milisegundos, Mix en 100 por ciento, Listen apagado y Gain en 0 dB. Los valores se
guardan en la sesión del host y se pueden automatizar. En la interfaz los números se
muestran enteros; los cálculos internos trabajan en precisión doble y los cambios de
parámetro se suavizan para que no se escuchen saltos.

## Cómo está organizado el código

El proyecto está partido en un núcleo de audio y una envoltura por formato. El núcleo no
incluye cabeceras de ningún formato y las envolturas no hacen procesamiento de audio.

- `Studio76Turbo.h`: declaración de la clase, parámetros y estado del compresor.
- `Studio76TurboProc.cpp`: todo el procesamiento de audio.
- `Studio76TurboVST3.cpp`: envoltura de VST3.
- `Studio76TurboCLAP.cpp`: envoltura de CLAP.
- `Studio76TurboAU.cpp`: envoltura de Audio Unit para macOS.
- `au-info.plist`: datos del paquete de Audio Unit.
- `CMakeLists.txt`: construcción de los formatos según el sistema.
- `LICENSE`: texto de la licencia.

## Dependencias que hay que instalar

El repositorio trae solo el código. Cada persona consigue sus dependencias por su cuenta.

- **SDK de VST3**, versión 3.8.1.
- **Cabecera de CLAP**, versión 1.2.10.
- **CMake**, versión 3.25 o superior.
- **Compilador de C++17**: GCC o Clang en Linux, MSVC en Windows, Clang de Xcode en macOS.
- **Xcode**, solo si se quiere construir el Audio Unit en macOS.

El Audio Unit usa la envoltura que trae el propio SDK de VST3, así que no hace falta
ningún SDK adicional. No se requiere ninguna otra biblioteca.

## Dónde se acomodan las dependencias

El archivo de construcción busca las dependencias en una carpeta llamada `Dependencias`
que debe quedar al lado de la carpeta donde está el código, es decir, un nivel arriba. Si
se trabaja con la estructura completa del proyecto, la distribución queda así:

```
NombreDelProyecto/
├── Codigo Fuente/
│   └── recursos/         (imágenes que usa este README)
├── Dependencias/
│   ├── clap/             (cabecera de CLAP, versión 1.2.10)
│   ├── vst3sdk/          (SDK de VST3, versión 3.8.1)
│   └── build/            (carpeta de compilación, se crea sola)
└── Binarios/             (aquí quedan los archivos ya compilados)
```

Si se clona el repositorio tal cual, conviene crear una carpeta contenedora, clonar dentro
de ella con el nombre `Codigo Fuente` y crear `Dependencias` como carpeta hermana. Así
queda la misma estructura y no hay que tocar nada del código:

```
mkdir Studio76Turbo
cd Studio76Turbo
git clone https://github.com/israelftci/Studio76Turbo.git "Codigo Fuente"
mkdir Dependencias
```

De la cabecera de CLAP se necesita la carpeta `include` completa dentro de
`Dependencias/clap`. Del SDK de VST3 se necesita el contenido completo del SDK dentro de
`Dependencias/vst3sdk`, sin recortar carpetas.

## Compilación en Linux

Con las dependencias ya colocadas, desde la carpeta del proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -DCMAKE_BUILD_TYPE=Release
cmake --build Dependencias/build -j4
```

La compilación produce dos archivos:

- El paquete `Studio 76 Turbo.vst3` dentro de `Dependencias/build`.
- El archivo `Studio 76 Turbo.clap` dentro de `Dependencias/build/CLAP`.

Si no aparecen a la vista, se localizan con:

```
find Dependencias/build -name "*.vst3" -o -name "*.clap"
```

## Compilación en Windows

El mismo archivo de construcción detecta Windows y usa el archivo de entrada y los
parámetros de MSVC. Con el compilador de Visual Studio instalado, desde la carpeta del
proyecto:

```
cmake -S "Codigo Fuente" -B Dependencias/build -G "Visual Studio 17 2022" -A x64
cmake --build Dependencias/build --config Release -j4
```

Se generan el paquete de VST3 y el archivo de CLAP, ambos de 64 bits.

## Compilación en macOS

En macOS se puede construir VST3 y CLAP de la misma forma que en Linux, y el Audio Unit
solo se genera con Xcode. La construcción del AU necesita el generador de Xcode y la
variable `XCODE` activa:

```
cmake -S "Codigo Fuente" -B Dependencias/build -G Xcode
cmake --build Dependencias/build --config Release
```

Si solo se quiere VST3 y CLAP, se compila con el generador normal y sin la parte del AU.

## Instalación

Linux:

- Copiar la carpeta `Studio 76 Turbo.vst3` a `~/.vst3`.
- Copiar el archivo `Studio 76 Turbo.clap` a `~/.clap`.

Windows:

- Copiar la carpeta `Studio 76 Turbo.vst3` a `C:\Program Files\Common Files\VST3`.
- Copiar el archivo `Studio 76 Turbo.clap` a `C:\Program Files\Common Files\CLAP`.

macOS:

- Copiar la carpeta `Studio 76 Turbo.vst3` a `/Library/Audio/Plug-Ins/VST3`.
- Copiar el archivo `Studio 76 Turbo.clap` a `/Library/Audio/Plug-Ins/CLAP`.
- Copiar el componente de Audio Unit a `/Library/Audio/Plug-Ins/Components`.

## Uso

En el host se agrega como efecto en la pista o en el bus, desde el menú de plugins.
Aparece con el nombre Studio 76 Turbo en la categoría de efectos. Al abrirlo se ven los
controles. El valor se puede arrastrar o escribir a mano con doble clic sobre el número.
La imagen del inicio muestra la ventana del plugin abierta en Ardour.

Orden recomendado para empezar:

1. Poner Mix en 100 y Gain en 0, y comparar con el plugin apagado.
2. Bajar Threshold hasta que el compresor empiece a trabajar en los picos que se quieran
   controlar.
3. Encender Listen para escuchar lo que se está quitando y afinar el umbral.
4. Elegir el paso de Ratio y ajustar Attack y Release al material.
5. Compensar el nivel con Gain y, si hace falta, abrir un poco el Mix para conservar
   transitorios.

## Uso del código, créditos y forks

El código se puede usar, estudiar, modificar y redistribuir. No es de uso libre sin
condiciones: se pide mantener la autoría.

- **Crédito obligatorio.** Cualquier uso del código, del plugin o de una versión modificada
  debe indicar que el trabajo original es de Israel Torres para Aliento Studio.
- **Producciones.** Si el plugin se usa en una producción musical, audiovisual, en vivo o
  de cualquier otro tipo, se debe hacer referencia al plugin y a su autor en los créditos
  de esa producción, en el lugar donde se acreditan las herramientas utilizadas.
- **Forks y derivados.** Toda versión modificada, derivada o fork debe mostrar en una
  ventana visible, dentro del propio plugin, la autoría inicial con este texto como base:

  ```
  Basado en Studio 76 Turbo
  Creado por Israel Torres para Aliento Studio
  ```

  Esa ventana debe quedar a la vista del usuario, no escondida en un archivo de texto ni en
  un comentario del código.
- **Nombre y datos de autoría.** No se deben borrar ni alterar los datos de autoría que ya
  están en el código. Si se agregan modificaciones, se agrega el crédito de quien las hizo
  y se conserva el original.
- **Licencia.** El proyecto se publica bajo la GNU General Public License, versión 3. El
  texto completo está en el archivo `LICENSE`, y sus condiciones se aplican junto con los
  créditos descritos arriba.

Cualquier duda sobre estos términos se consulta antes de publicar una versión modificada.
