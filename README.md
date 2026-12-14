# Trabalho 2: Branch-and-Bound

## Como compilar e executar

Compilar:

    make

Executar um caso:

    ./bb < casos/caso01.txt

Executar mostrando a árvore, nó a nó:

    ./bb -t < casos/caso01.txt

Rodar a bateria de testes (pastas entrada/ e esperado/):

    make run

Rodar os casos da pasta casos/ (seção 7):

    make casos

## Principais decisões de implementação

- **Simplex fora do main:** as chamadas das duas fases saíram do main e foram para simplex.hpp e simplex.cpp. Viraram a função resolverProgramacaoLinear.
- **Leitura da linha INT:** nova função lerVariaveisInteiras, no leitorCaso. Marca quais variáveis são inteiras.
- **Novo status FALHA_NUMERICA:** para não ser confundido com INVIAVEL.
- **branchAndBound.hpp e branchAndBound.cpp:** montar o nó, ramificar, podar, guardar o incumbente e imprimir.
- **Linhas de ramificação:** cada nó guarda só a sua lista de ramificações (variável, operador e valor). Elas entram no fim das restrições originais.
- **Pilha de nós:** é um vetor dinâmico, sem recursão.
- **Resultado:** a análise de soluções múltiplas e degeneradas do Trabalho 1 saiu. Agora a função imprimirResultado mostra STATUS, Z, X, NOS e INCUMBENTES.

## Regra de poda

Cada nó é testado nesta ordem:

1. **Inviável:** a relaxação não tem solução. O nó é descartado.
2. **Limitante:** o Z do nó não supera o do incumbente. O nó é descartado, porque os filhos nunca seriam melhores que ele. Empate também é podado: vale a primeira solução encontrada.
3. **Inteira:** a solução vira o novo incumbente. Não é preciso ramificar.

Se nenhum caso valer, o nó é ramificado. Em MIN, o programa compara -Z, então maior é sempre melhor.

## Ordem de empilhamento dos filhos

O filho >= é empilhado primeiro e o <= depois. Como a pilha devolve o último que entrou, o <= é explorado antes.

Exemplo: com x1 = 2.25, empilha x1 >= 3, depois x1 <= 2. O próximo nó é x1 <= 2.

## Casos de teste próprios

Ficam na pasta casos/.

- **meuteste01:** minimização com x1 e x3 inteiras e x2 contínua. Testa a poda por empate. Resultado: Z = 38, em 7 nós.
- **meuteste02:** entrada sem a linha INT. Testa se o problema é resolvido como PL comum, só com a raiz. Resultado: Z = 20.4, em 1 nó.

## Resultado da bateria

    grupo A: 12/12
    grupo B: 8/8
    grupo C: 8/8
    grupo D: 5/5
    TOTAL: 33/33  (avisos: 0)

## Estudo da instância c07

Problema com 5 variáveis inteiras, não binárias. Ótimo: Z = 64, em 43 nós.

**Decisões dos nós**

| decisão | nós |
|---|---|
| ramifica | 21 |
| inviável | 7 |
| poda por limitante | 11 |
| inteira | 4 |

**Atualizações do incumbente**

| nó | incumbente | melhor nó aberto | gap |
|---|---|---|---|
| P9 | 56 | 66.772861 | 10.772861 |
| P16 | 61 | 66.772861 | 5.772861 |
| P22 | 63 | 66.772861 | 3.772861 |
| P34 | 64 | 66.772861 | 2.772861 |

O melhor nó aberto é sempre x3 >= 3, filho da raiz. Como ainda não foi resolvido, vale o Z do pai.

**Enumeração completa**

Como as variáveis não são binárias, a conta não é 2^n. Pelas restrições, x1 e x3 vão de 0 a 5, e x2, x4 e x5 vão de 0 a 4. São 6 x 5 x 6 x 5 x 5 = 4500 combinações. O Branch-and-Bound resolveu 43 nós, cerca de 99% a menos.

## Ordem de exploração e tamanho da árvore

A ordem de exploração e a regra de ramificação não mudam o ótimo. Ramificar não perde nenhuma solução inteira, e a poda só descarta nós que não podem melhorar o incumbente. O tamanho da árvore muda porque a regra de ramificação define quais nós são criados, e a ordem define quando surge um bom incumbente. Quanto antes ele surge, mais nós são podados. No c07, o ótimo foi sempre 64, mas a árvore teve 43 nós com o filho <= primeiro, 53 com o filho >= primeiro e 77 ramificando na variável mais fracionária.

## Uso de IA

- **Simplex:** a IA agilizou a transformação do Simplex do Trabalho 1 em uma função, criando simplex.hpp e simplex.cpp.
- **Etapas:** a IA foi utilizada para dividir o trabalho em etapas cada uma com um passo a passo sem exemplos de código inicialmente. Escrevi o código a partir deles, e a IA revisou e apontou os erros que não consegui resolver por conta própria após uma série de tentativas.
- **Makefile:** ajustes no Makefile.