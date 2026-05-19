# RPG Combat System · Sistema de Combate por Turnos

> [English](#english) · [Español](#español)

---

## English

A turn-based RPG combat simulator written in **C++17**, built as an integrative exercise for the course *Algoritmos y Estructuras de Datos Avanzadas (AyEDA)*. It covers templates, inheritance, polymorphism, operator overloading, custom exceptions, and manual memory management.

### Concepts covered

| Concept | Where |
|---|---|
| Class template | `Stat<T>` |
| Inheritance & abstract class | `Character` ← `Warrior`, `Mage` |
| Dynamic polymorphism | `attack()`, `describe()` |
| Operator overloading | `+=`, `-=`, `==`, `<<` |
| Custom exceptions | `InvalidStat`, `DeadCharacter`, `NotEnoughMana`, `PartyFull` |
| Rule of 3 | `Party` |
| `dynamic_cast` | winner identification in `main` |

### Project structure

```
rpg_combat/
├── include/
│   ├── exceptions.h    # all custom exceptions
│   ├── stat.h          # Stat<T> template (header-only)
│   ├── character.h     # abstract base class Character
│   ├── warrior.h       # concrete class Warrior
│   ├── mage.h          # concrete class Mage
│   └── party.h         # Party (dynamic array of Character*)
├── src/
│   └── main.cpp        # entry point
├── tests/
│   └── test.txt        # sample input file
├── assignment.md       # full problem statement (in Spanish)
├── CMakeLists.txt
├── Makefile
└── .gitignore
```

### Build

**Make:**
```bash
make        # build ./rpg_combat
make run    # build and run with tests/test.txt
make clean  # remove the binary
```

**CMake:**
```bash
cmake -B build
cmake --build build
./build/rpg_combat tests/test.txt
```

### Usage

```bash
./rpg_combat <input_file>
```

Each line of the input file defines one character:
```
warrior <name> <hp_current> <hp_max> <damage>
mage    <name> <hp_current> <hp_max> <mp_current> <mp_max> <spell_damage>
```

Characters with invalid stats are rejected and an error is printed. The program runs round by round — press **Enter** to advance — until a single winner remains.

**Sample input (`tests/test.txt`):**
```
warrior Arthur  100 100 25
mage    Merlin   60  60 100 100 50
warrior Morgana  80  80 30
mage    Zara    120 100 100 100 50   ← invalid HP, rejected
```

### Assignment

See [assignment.md](assignment.md) for the full problem statement with detailed specifications for each class.

---

## Español

Simulador de combate por turnos al estilo RPG escrito en **C++17**, desarrollado como ejercicio integrador de la asignatura *Algoritmos y Estructuras de Datos Avanzadas (AyEDA)*. Cubre plantillas, herencia, polimorfismo, sobrecarga de operadores, excepciones personalizadas y gestión manual de memoria.

### Conceptos que se trabajan

| Concepto | Dónde |
|---|---|
| Clase plantilla | `Stat<T>` |
| Herencia y clase abstracta | `Character` ← `Warrior`, `Mage` |
| Polimorfismo dinámico | `attack()`, `describe()` |
| Sobrecarga de operadores | `+=`, `-=`, `==`, `<<` |
| Excepciones personalizadas | `InvalidStat`, `DeadCharacter`, `NotEnoughMana`, `PartyFull` |
| Rule of 3 | `Party` |
| `dynamic_cast` | identificación del ganador en `main` |

### Estructura del proyecto

```
rpg_combat/
├── include/
│   ├── exceptions.h    # todas las excepciones
│   ├── stat.h          # plantilla Stat<T> (solo cabecera)
│   ├── character.h     # clase base abstracta Character
│   ├── warrior.h       # clase concreta Warrior
│   ├── mage.h          # clase concreta Mage
│   └── party.h         # Party (array dinámico de Character*)
├── src/
│   └── main.cpp        # punto de entrada
├── tests/
│   └── test.txt        # fichero de entrada de ejemplo
├── assignment.md       # enunciado completo del ejercicio
├── CMakeLists.txt
├── Makefile
└── .gitignore
```

### Compilación

**Make:**
```bash
make        # compila ./rpg_combat
make run    # compila y ejecuta con tests/test.txt
make clean  # elimina el binario
```

**CMake:**
```bash
cmake -B build
cmake --build build
./build/rpg_combat tests/test.txt
```

### Uso

```bash
./rpg_combat <fichero_de_entrada>
```

Cada línea del fichero define un personaje:
```
warrior <nombre> <hp_actual> <hp_max> <daño>
mage    <nombre> <hp_actual> <hp_max> <mp_actual> <mp_max> <daño_hechizo>
```

Los personajes con estadísticas inválidas se descartan imprimiendo el error. El programa corre ronda a ronda — pulsa **Enter** para avanzar — hasta que queda un único superviviente.

**Ejemplo de entrada (`tests/test.txt`):**
```
warrior Arthur  100 100 25
mage    Merlin   60  60 100 100 50
warrior Morgana  80  80 30
mage    Zara    120 100 100 100 50   ← HP inválido, se descarta
```

### Enunciado

Consulta [assignment.md](assignment.md) para el enunciado completo con la especificación detallada de cada clase.

---

*AyEDA · Tema 1 · Ejercicio integrador*
