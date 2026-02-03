```mermaid

classDiagram
    %% Relaciones
    Simulator *-- Tape : Composición
    Simulator *-- Ant : Composición
    Ant ..> Tape : Usa / Depende

    %% Definición de Clases
    class Tape {
        -int sizeX
        -int sizeY
        -Grid data
        +Tape(int sx, int sy)
        +Tape(string filename)
        +getColor(int x, int y) : bool
        +setColor(int x, int y, bool val)
        +operator<<() : ostream
    }

    class Ant {
        -int x
        -int y
        -int orientation
        +move(Tape &tape)
        +operator<<() : ostream
    }

    class Simulator {
        -Tape tape
        -Ant ant
        -int steps
        +Simulator(string configFile)
        +step()
        +isFinished() : bool
        +saveState(string filename)
    }

    note for Tape "Representa la cuadrícula.<br>Responsable de visualizarse (operator<<)<br> y gestionar celdas."
    note for Ant "Guarda orientación (0..3) y posición.<br>Calcula movimiento según reglas."
    note for Simulator "Gestiona el bucle principal y <br> contiene los objetos."

```