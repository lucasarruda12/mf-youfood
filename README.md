# mf-youfood

```mermaid
flowchart TD
    U[UI] --> Tm
    U --> Em
    U --> Cm
    subgraph Abstract
    Tm[Top] --> Cm[Context]
    Tm --> Em[Error]
    Om[Orders] --> Cm
    Km[Kitchen] --> Cm
    Km --> Em
    Km --> Om
    Tm --> Km
    end

    U[UI] --> T
    U --> C
    subgraph Implementation
    T[Top] --> C[Context]
    T --> E[Error]
    O[Orders] --> C
    subgraph Kitchen
        K[Kitchen] --> Q[Queue]
    end
    Q --> C
    K --> O
    K --> E
    K --> C
    T --> K
    end
```
