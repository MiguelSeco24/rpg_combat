# Ejercicio Integrador — Tema 1
## Sistema de Combate por Turnos (RPG)

| | |
|---|---|
| **Asignatura** | Algoritmos y Estructuras de Datos Avanzadas |
| **Tema** | Tema 1 · C++ y Programación Orientada a Objetos |
| **Conceptos** | Plantillas · Herencia · Polimorfismo · Operadores · Excepciones · Rule of 3 |

---

Se pide diseñar e implementar en C++ un sistema de combate por turnos al estilo RPG. El sistema gestiona distintos tipos de personajes agrupados en un equipo (`Party`) que luchan entre sí hasta que queda un único superviviente. El objetivo del ejercicio es aplicar en un único problema coherente todos los mecanismos del Tema 1: plantillas, sobrecarga de operadores, herencia, polimorfismo dinámico, excepciones personalizadas y gestión manual de memoria.

---

## Estructura de ficheros

```
rpg_combat/
├── include/
│   ├── exceptions.h      <- todas las excepciones del proyecto
│   ├── stat.h            <- plantilla Stat<T> (solo cabecera)
│   ├── character.h       <- clase base abstracta Character
│   ├── warrior.h         <- clase concreta Warrior
│   ├── mage.h            <- clase concreta Mage
│   └── party.h           <- clase Party
├── src/
│   └── main.cpp
├── tests/
│   └── test.txt          <- fichero de entrada de ejemplo
├── CMakeLists.txt
└── Makefile
```

> **Nota:** dado que `Stat` es una plantilla, toda su implementación va en el fichero de cabecera `stat.h` — no tiene `.cpp` asociado. El resto de clases están también definidas en sus cabeceras usando `inline static` de C++17, por lo que el único fichero fuente compilable es `src/main.cpp`.

---

## Parte 1 — Plantilla `Stat`

Implementa una clase plantilla `Stat<T>` que representa una estadística numérica (vida, maná…) con un valor actual y un valor máximo, ambos de tipo `T`. Toda su implementación va en `include/stat.h`.

### Constructor y validación

- Recibe `max` y `current` (en ese orden). Si `current > max` o cualquiera es negativo, lanza `InvalidStat<T>` (ver `exceptions.h`).

### Selectores

- `current()` y `max()` — devuelven los valores correspondientes.
- `isEmpty()` — devuelve `true` si el valor actual es cero.

### Operadores

- `operator+=` — suma al valor actual sin superar el máximo.
- `operator-=` — resta al valor actual sin bajar de cero.
- `operator==` — dos stats son iguales si tienen el mismo `current` y el mismo `max`.
- `operator<<` — imprime con el formato `"47/100"`.

---

## Parte 2 — Jerarquía de personajes

La jerarquía de clases es:

```
     Character        <- clase base abstracta
      /       \
  Warrior    Mage     <- clases concretas
```

### `Character` (clase base abstracta) — `include/character.h`

Define la interfaz común a todos los personajes.

- El constructor recibe un nombre (`std::string`) y un `Stat<int>` de vida. Incrementa un contador estático privado.
- Destructor virtual.
- Método virtual puro `attack(Character& target)` — ataca al objetivo llamando a `receiveDamage()` sobre él.
- `receiveDamage(int amount)` — resta puntos de vida. Si el personaje ya está muerto al recibir daño, lanza `DeadCharacter`.
- `isAlive()` — devuelve `true` si la vida actual es mayor que cero.
- Método virtual `describe()` — devuelve un `std::string` con el formato:
  ```
  [Character] Arthur HP: 80/100
  ```
  Las clases derivadas lo sobreescriben añadiendo sus propias estadísticas.
- Método estático `totalCharacters()` — devuelve el número de personajes actualmente vivos (el contador se incrementa en el constructor y se decrementa en el destructor).
- `operator<<` — imprime el resultado de `describe()`.

> **Consejo C++17:** puedes declarar el contador estático directamente en la cabecera con `inline static int count_{0}` sin necesidad de definirlo en un `.cpp` separado.

### `Warrior` (clase concreta) — `include/warrior.h`

Guerrero físico con daño fijo.

- Constructor: nombre, `Stat<int>` de vida, daño base (`int`).
- `attack(Character& target)` — inflige exactamente el daño base al objetivo.
- `describe()` — formato:
  ```
  [Warrior] Arthur HP: 80/100 ATK: 25
  ```

### `Mage` (clase concreta) — `include/mage.h`

Mago con maná.

- Constructor: nombre, `Stat<int>` de vida, `Stat<int>` de maná, daño de hechizo (`int`).
- `attack(Character& target)` — cuesta 20 de maná. Si no hay maná suficiente, lanza `NotEnoughMana` sin atacar. Si hay maná, lo descuenta y aplica el daño.
- `describe()` — formato:
  ```
  [Mage] Merlin HP: 40/60 MP: 30/100 SPL: 50
  ```

---

## Parte 3 — `Party`

La clase `Party` agrupa punteros a `Character` en un array dinámico. **Es dueña del array pero NO de los personajes** — no hace `delete` sobre los punteros que almacena. Implementa la **rule of 3**. Vive en `include/party.h`.

- Constructor que recibe la capacidad máxima.
- `add(Character*)` — añade un personaje. Si el array está lleno, lanza `PartyFull`.
- `size()` — número actual de miembros.
- `operator[]` — devuelve el puntero en esa posición. Si el índice está fuera de rango, lanza `std::out_of_range`.
- `operator<<` — imprime todos los personajes usando `<<` sobre cada uno.
- `eliminateDead()` — elimina del array los personajes muertos, desplazando los vivos hacia la izquierda. No libera los objetos apuntados; eso es responsabilidad del `main`.

> **Nota sobre la rule of 3:** el constructor de copia y el operador de asignación copian únicamente el array de punteros (copia superficial), no los objetos apuntados. El destructor libera el array con `delete[]` pero no llama a `delete` sobre cada puntero.

---

## Parte 4 — Excepciones (`include/exceptions.h`)

Define todas las excepciones en un único fichero de cabecera. Todas derivan de `std::exception` y sobreescriben `what()`.

| Excepción | Cuándo se lanza |
|---|---|
| `InvalidStat<T>` | `Stat` con `current > max` o valores negativos. |
| `DeadCharacter` | Se llama a `receiveDamage()` sobre un personaje ya muerto. |
| `NotEnoughMana` | El mago no tiene al menos 20 de maná para atacar. |
| `PartyFull` | Se intenta añadir un personaje a una party llena. |

---

## Parte 5 — `main` (`src/main.cpp`)

El programa recibe como único argumento la ruta a un fichero de texto que describe los personajes. Cada línea define un personaje con el siguiente formato:

```
warrior <name> <hp_current> <hp_max> <damage>
mage    <name> <hp_current> <hp_max> <mp_current> <mp_max> <spell_damage>
```

### Ejemplo de fichero de entrada (`tests/test.txt`)

```
warrior Arthur  100 100 25
mage    Merlin   60  60 100 100 50
warrior Morgana  80  80 30
mage    Zara    120 100 100 100 50
```

La línea de Zara tiene una estadística inválida (`hp_current > hp_max`) y debe ser capturada por un `try/catch` que imprima `what()` y continúe la ejecución sin añadir ese personaje.

### Comportamiento del programa

1. **Lectura y creación de personajes** — lee el fichero línea a línea y crea cada personaje en el heap con `new`. Los personajes inválidos se descartan tras capturar `InvalidStat<int>`.

2. **Contador estático** — imprime `Character::totalCharacters()`. Tras descartar a Zara, el valor será 3.

3. **Party** — crea una `Party` con capacidad igual al número de personajes válidos y los añade. La adición puede lanzar `PartyFull`.

4. **Bucle de combate** — mientras quede más de un personaje en la party:
   - Imprime el estado de la party al inicio de la ronda.
   - Cada personaje ataca al siguiente en el array (el último ataca al primero). Los ataques se envuelven en `try/catch` que captura `DeadCharacter` y `NotEnoughMana`.
   - Llama a `eliminateDead()` para retirar los caídos y libera su memoria con `delete`.
   - Imprime el estado de la party al final de la ronda.
   - Pausa esperando `Enter` (`std::cin.get()`).

5. **Ganador** — al salir del bucle queda exactamente un personaje. Imprime su descripción y usa `dynamic_cast<Mage*>` para determinar si es un mago o un guerrero.

---

## Requisitos técnicos

- Usar `override` en todos los métodos virtuales redefinidos.
- El destructor de `Character` debe ser virtual.
- No usar `std::vector` en `Party` — gestiona su propio array dinámico con `new`/`delete[]`.
- Inicialización con llaves `{}` en constructores para evitar conversiones implícitas.
- Estándar C++17 (`-std=c++17`).

---

## Scope esperado

La complejidad de este ejercicio está en los **mecanismos de C++**, no en el dominio. Un `main` de unas 70 líneas y unas 150 líneas de cabeceras es un tamaño razonable.

---

*AyEDA · Tema 1 · Ejercicio integrador*
