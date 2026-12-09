# Practica 06

## Compilacion

Desde `Ejercicio01_MVC/`:

```powershell
# Windows
javac -cp "lib\sqlite-jdbc.jar" *.java
```

```bash
# Linux
javac -cp "lib/sqlite-jdbc.jar" *.java
```

Desde `Ejercicio02_Patrones/ParteA_Observer/`, `Ejercicio02_Patrones/ParteA_Strategy/` o `Ejercicio02_Patrones/ParteA_Command/`:

```bash
g++ main.cpp -o main
```

Desde `Ejercicio02_Patrones/ParteB_Integracion/`:

```bash
g++ main.cpp Bateria.cpp ModoEnergiaStrategy.cpp Usuario.cpp Comando.cpp PanelControl.cpp -o bateria_consola
```

Con interfaz grafica Qt6 desde `Ejercicio02_Patrones/ParteB_Integracion/`:

```bash
cmake -S . -B build
cmake --build build
```

## Ejecucion

Desde `Ejercicio01_MVC/`:

```powershell
# Windows
java -cp ".;lib\sqlite-jdbc.jar" Main
```

```bash
# Linux
java -cp ".:lib/sqlite-jdbc.jar" Main
```

Desde `Ejercicio02_Patrones/ParteA_Observer/`, `Ejercicio02_Patrones/ParteA_Strategy/` o `Ejercicio02_Patrones/ParteA_Command/`:

```bash
./main
```

Desde `Ejercicio02_Patrones/ParteB_Integracion/`:

```bash
./bateria_consola
```

Con interfaz grafica Qt6 desde `Ejercicio02_Patrones/ParteB_Integracion/`:

```bash
./build/bateria_gui
```
