---
marp: true
theme: default
paginate: true
title: Práctica 1 — Hormiga de Langton
---

# Práctica 1  
## Hormiga de Langton

**Algoritmos y Estructuras de Datos Avanzadas**  
Grado en Ingeniería Informática

---

## Objetivo de la práctica

- Diseñar **tipos de datos definidos por el usuario**
- Aplicar **diseño orientado a objetos**
- Repartir correctamente **responsabilidades**
- Implementar una simulación en **C++ moderno**

> La práctica no va de la hormiga  
> va de **cómo estructuramos el programa**

---

## ¿Qué vamos a diseñar?

Un programa formado por **tres entidades principales**:

- `Tape` → el mundo
- `Ant` → el agente
- `Simulator` → el coordinador

Cada clase tiene **una responsabilidad clara**

---

## Diseño general (visión conceptual)

```
Simulator
 ├── Tape
 └── Ant
```

- `Simulator` **contiene** la cinta y la hormiga  
- `Ant` **usa** la cinta para decidir  
- `Tape` **no sabe nada** de la hormiga  

---

## Clase `Tape`

### Responsabilidad
Representar la cinta bidimensional y su estado

---

## Clase `Tape`

### Debe hacer
- Guardar el color de cada celda
- Permitir consultar/modificar una celda
- Cargarse desde fichero
- Mostrarse por pantalla

---

## Clase `Tape`

### No debe hacer
- Aplicar reglas
- Conocer a la hormiga
- Controlar la simulación

---

## Clase `Ant`

### Responsabilidad
Modelar el comportamiento de la hormiga

---

## Clase `Ant`

### Debe hacer
- Conocer su posición y orientación
- Consultar el color de la celda actual
- Girar, cambiar la celda y avanzar

---

## Clase `Ant`

### No debe hacer
- Gestionar pasos
- Controlar el final de la simulación

---

## Clase `Simulator`

### Responsabilidad
Coordinar la simulación

---

## Clase `Simulator`

### Debe hacer
- Crear `Tape` y `Ant`
- Ejecutar pasos de simulación
- Mostrar el estado global
- Controlar condiciones de parada

---

## Diagrama

![h:500px](diagram.png)


---


## Orientación: `enum class`

Nunca usar enteros *mágicos*:

```cpp
enum class Direction { Left, Right, Up, Down };
```

---

## Orientación: `enum class`

<div style="display: grid; grid-template-columns: 1fr 1fr; gap: 20px;">
<div>

### Con `enum class`
```cpp
Direction dir = Direction::Up;

if (dir == Direction::Up) {
    // mover hacia arriba
}
```
</div>
<div>

### Con enteros
```cpp
int dir = 2; // ¿qué significa 2?
if (dir == 2) {
    // ¿arriba? ¿abajo?
}
```

</div>
</div>

Ventajas:
- Más legible
- Más seguro (tipado fuerte)
- Evita errores difíciles de detectar

---

## Esqueleto — `Tape.h`

```cpp
#pragma once
#include <vector>
#include <iostream>

class Tape {
public:
    Tape(int sizeX, int sizeY);

    bool getCell(int x, int y) const;
    void flipCell(int x, int y);

    friend std::ostream& operator<<(std::ostream&, const Tape&);

private:
    int sizeX_, sizeY_;
    std::vector<std::vector<bool>> cells_;
};
```

---

## Esqueleto — `Ant.h`

```cpp
#pragma once
#include <iostream>
#include "Tape.h"

enum class Direction { Left, Right, Up, Down };

class Ant {
public:
    Ant(int x, int y, Direction dir);

    void step(Tape& tape);

    friend std::ostream& operator<<(std::ostream&, const Ant&);

private:
    int x_, y_;
    Direction dir_;

    void turnLeft();
    void turnRight();
    void move();
};
```

---

## Esqueleto — `Simulator.h`

```cpp
#pragma once
#include "Tape.h"
#include "Ant.h"

class Simulator {
public:
    Simulator(const Tape& tape, const Ant& ant);

    void run();

private:
    Tape tape_;
    Ant ant_;
    int steps_;

    void step();
    bool isFinished() const;
};
```

---

## Idea clave

> Esta práctica no va de la hormiga  
> va de **diseñar bien las clases**