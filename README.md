# Youfood

Um sistema formalmente verificado* para controle de pedidos em um restaurante.

## Scripts de teste

Os cenários testam diretamente a API C gerada pelo Atelier B. Gere primeiro a
implementação em `lang/` (ou em `lang/c/`) e execute:

```bash
./scripts/build.sh
./scripts/run-scenarios.sh all
```

Cenários disponíveis:

- `happy`: criação, colocação, cozinha, despacho, entrega e devolução;
- `validation`: endereços, usuários, produtos, quantidades e descarte inválidos;
- `capacity`: limites da fila e da cozinha;
- `dispatch`: contador vazio, várias atribuições e envio de motorista ocupado.

Os mesmos cenários podem ser escolhidos pelo make:

```bash
make test-happy
make test-validation
make test-capacity
make test-dispatch
make test-scenarios
```

*O trabalho não incluia provar as definições, então eu acho que o jeito melhor de dizer isso seria que o sistema é formalmente especificado.

```mermaid

flowchart TD
    U[UI] --> Tm
    U --> Em
    U --> Cm
    subgraph Abstract
    Tm[Top] --> Ym[Youfood]
    Ym --> Cm[Context]
    Ym --> Em[Error]
    Om[Orders] --> Cm
    Km[Kitchen] --> Cm
    Tm --> Em
    Ym --> Om
    Ym --> Km
    Ym --> Dm[Drivers]
    Om --> Am[Address]
    Ym --> Am
    Dm --> Am
    Am --> Cm
    end

    U[UI] --> T
    U --> C
    subgraph Implementation
    T[Top] --> Y
    T --> E
    Y[Youfood] --> C[Context]
    Y --> E[Error]
    Y --> D[Drivers]
    D --> C
    O[Orders] --> C
    subgraph Kitchen
        K[Kitchen] --> Q[Queue]
    end
    D --> A[Adress]
    O --> A
    Y --> A
    A --> C
    Q --> C
    Y --> O
    K --> C
    Y --> K
    end
```

## Decisões de Arquitetura

Eu queria muito ter um botão formalmente verificado que gerasse a melhor rota para os N entregadores. Bati a cara em dois problemas:

- Isso é um caxeiro viagante (com múltiplos caxeiros), então a complexidade do algoritmo exato tá em O(N * D)!
- Como as operações a nível de abstração são realizadas em paralelo, eu não posso fazer nada do tipo "se essa solução tem custo melhor do que a melhor solução encontrada até agora, então ela é a nova melhor solução". Tudo acontece em paralelo. Inclusive, isso implica (:D) que eu não posso chamar várias vezes uma operação de uma máquina importada na mesma máquina abstrata. Então não dá pra colocar todos os M pedidos prontos em todos os D entregadores de uma vez.

Soluções que eu encontrei pra isso:

- Dividir os endereços em 4 zonas. Assim, a gente consegue ter mais de 4 endereços sem que o tempo de execução para encontrar uma solução exata exploda. Os endereços que ficam na mesma zona tem distância 1 entre si, e pra ir de uma zona a outra tem uma distância de verdade. Para garantir que a melhor solução não seja sempre só colocar um entregador por zona, que é muito chato, eu coloquei também uma penalidade pra enviar um entregador.
- No lugar de o botão gerar a melhor solução toda de uma vez, ele gera a melhor solução, mas só executa um movimento dessa solução. Assim, eu garanto que a UI em C pode chamar essa operação até distribuir todos os pedidos e chegar na melhor solução, sem quebrar a ideia do atelier B de fazer só uma operação por vez!

Problemas com as soluções

- Não sei se vai funcionar como eu espero, talvez tenha uma solução muito ridícula e sem graça.
- Não sei se dá pra implementar isso. Com certeza não dá pra provar, mas aí não é preocupação nossa :P

## Sobre o uso de IA

Vou anexar aqui todas as conversas que eu tive com o Gemini sobre esse trabalho. Foram todas sobre a interface gráfica, a conexão com o componente `Top` e sobre amenizar trabalhos de corno.

Sobre a UI:
- https://share.gemini.google/8PYXUt5mJFf4 (primeira convesa, inclui papos sobre o `Top`)
- https://share.gemini.google/ZeEyZ5nadDfT (sobre a parte da cozinha)
- https://share.gemini.google/o4sOQmMuifS4 (sobre a parte dos entregadores)

Sobre trabalho de corno:
- https://share.gemini.google/ZCY3aM6PHDnL
