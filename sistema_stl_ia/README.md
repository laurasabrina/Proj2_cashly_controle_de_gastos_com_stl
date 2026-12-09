# Nome do sistema

Atividade da Unidade 3 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

A descrição completa está em `DESCRICAO.md`.

## Arquivos

```text
.                                                                          
├── AGENTS.md       regras que a IA lê antes de cada pedido                
├── DESCRICAO.md    a descrição do sistema, escrita por você               
├── ENUNCIADO.md    a atividade                                            
├── PLANO.md        o plano feito com a IA                                 
├── README.md       este arquivo                                           
├── dados.txt       dados salvos pelo programa (ignorado pelo Git)         
├── testes/                                                                
│   ├── testar.sh                                                          
│   ├── teste1.in                                                          
│   ├── teste1.out                                                         
│   ├── teste2.in                                                          
│   ├── teste2.out                                                         
│   ├── teste3.in                                                          
│   ├── teste3.out   
│   ├── teste4_entradas_invalidas.in                                                          
│   ├── teste4_entradas_invalidas.out 
│   ├── teste5_sem_arquivo.in                                                          
│   └── teste5_sem_arquivo.out                                                       
├── include/                                                               
│   ├── Arquivo.hpp                                                        
│   ├── Carteira.hpp                                                       
│   ├── Categoria.hpp                                                      
│   └── Gasto.hpp                                                          
└── src/                                                                   
    ├── Arquivo.cpp                                                        
    ├── Carteira.cpp                                                       
    ├── Categoria.cpp                                                      
    ├── Gasto.cpp                                                          
    └── main.cpp   
```

## Compilar e executar

O programa carrega `dados.txt` ao iniciar (se existir) e salva ao sair.    
O arquivo fica na raiz do projeto e é ignorado pelo Git; para começar do zero, apague `dados.txt`.

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```

Para rodar os testes (compara a saída do programa com a saída esperada de
cada `.in` da pasta `testes/`):

```bash
bash testes/testar.sh
```

## Onde uso a STL

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

```text
|                Onde                |               O quê               |                   Por quê                      |
|------------------------------------|-----------------------------------|------------------------------------------------|
| include/Carteira.hpp               | map<string, Categorias>           | tem alguns comandos que eu preciso procurar    |
|                                    |                                   | pelo nome e o `map` faz isso sozinho, não deixa|
|                                    |                                   | chave repetida e ainda entrega a lista em ordem|
|                                    |                                   | alfabética. Se eu usasse um `vector`, a busca  |
|                                    |                                   | seria manual e não impediria duplicata.        |
|------------------------------------|-----------------------------------|------------------------------------------------|
| include/Carteira.hpp               | vector<Gasto>                     | as opções 04, 05, 06 e 07 percorrem a lista in-|
|                                    |                                   | teira e a opção 04 mostra na ordem de registro |
|                                    |                                   | o vector percorre por índice, de forma simples.|
|                                    |                                   | Se usasse um list não teria acesso por índice. |
|------------------------------------|-----------------------------------|------------------------------------------------|
| src/Carteira.cpp                   | set<string>                       | o set não repete e já sai em ordem alfabética: |
|                                    |                                   | se Alimentação teve 3 gastos no mês, o nome    |
|                                    |                                   | entra uma vez só. Um vector guardaria "Alimen- |
|                                    |                                   |tação" três vezes e eu teria que tirar a repeti-| 
|                                    |                                   | na mão.                                        |
|------------------------------------|-----------------------------------|------------------------------------------------|
| src/Carteira.cpp                   | map<string, double>               | mesma vantagem do map de categorias: busca pelo|
|                                    |                                   | nome sem repetir, em ordem alfabética (é o que |
|                                    |                                   | faz a opção 05 sair ordenada sem ordenar nada).|
|------------------------------------|-----------------------------------|------------------------------------------------| 
| src/Carteira.cpp                   | map<string, vector<Gasto>>        |o map organiza uma seção por categoria, em ordem|
|                                    |                                   |alfabética; o vector de cada categoria guarda os|
|                                    |                                   |gastos para o sort ordenar do maior p/ o menor. |
|------------------------------------|-----------------------------------|------------------------------------------------|
| src/Carteira.cpp                   | sort + greater<Gasto>()           | é o algoritmo padrão para ordenar um vector;   |
|                                    |                                   | greater inverte a ordem usando o operator> do  |
|                                    |                                   | Gasto (o desempate pela data fica no operator</|
|                                    |                                   | operator>). partial_sort só seria útil se      |
|                                    |                                   | quiséssemos só os 3 maiores — aqui mostramos   |
|                                    |                                   | todos.                                         |
|------------------------------------|-----------------------------------|------------------------------------------------|
| src/Carteira.cpp                   | find (algoritmo de <algorithm>)   | para comparar os ids um a um.                  |
|------------------------------------|-----------------------------------|------------------------------------------------|

```

## Como usei a IA

Escreva com as suas palavras:

*- Modelo usado:* Big Pickle (Unidade 2) e DeepSeek V4.1 Flash Free (Unidade 3)

*- Um pedido que deu certo, e por que você acha que deu certo:* Solicitei que a IA criasse a etapa 7, referente as opções 07, 08 e o aviso de estouro. Deu certo porque além de ter uma descrição clara em PLANO.md e DESCRICAO.md, informei detalhes adicionais como: em Disponível, o saldo fica negativo quando o limite é ultrapassado; e, o aviso de estouro aparece embaixo da categoria. Ou seja, dei informações claras e exemplos de saída para que a IA não precisasse adivinhar.

*- Um pedido que deu errado, o que veio errado e como você mudou o pedido:* Quando a IA estava implementando a etapa referente ao item 06 do menu, o relatório dos maiores gastos por categoria, ela estava passando informações de id em toda linha e a categoria repetida no fim, mesmo já aparecendo no cabeçalho da seção, da mesma forma que aparece ao escolher o item 04. Dessa maneira:  
```
Alimentação:
2 | 12/10/2026 | lanche | R$ 45.90 | Alimentação.  
```
Então solicitei detalhadamente o que queria mudar e passei um exemplo do antes e da saída esperada. Dessa maneira:
```
Precisamos fazer uma alteração referente a saída da opção 06. Já que será sepada por categoria, não é interessante que a categoria apareça duas vezes, basta aparecer apenas no inicio da listagem e também não é necessário que apareça o id do registro, por exemplo: 

saída atual:
Alimentação:
2 | 12/10/2026 | lanche | R$ 45.90 | Alimentação
Lazer:
7 | 05/10/2026 | parque aquático | R$ 80.00 | Lazer
Saúde:
4 | 16/10/2026 | suplemento | R$ 200.00 | Saúde
3 | 15/10/2026 | farmácia | R$ 150.00 | Saúde
Transporte:
6 | 03/10/2026 | passagens | R$ 75.80 | Transporte
5 | 10/10/2026 | gasolina | R$ 50.00 | Transporte

saída esperada: 
Alimentação:
12/10/2026 | lanche | R$ 45.90 

Lazer:
05/10/2026 | parque aquático | R$ 80.00 

Saúde:
16/10/2026 | suplemento | R$ 200.00 
15/10/2026 | farmácia | R$ 150.00 

Transporte:
03/10/2026 | passagens | R$ 75.80 
10/10/2026 | gasolina | R$ 50.00 
```

*- Uma coisa que a IA sugeriu e você recusou, e por quê:* A IA tinha comprado minha ideia inicial de colocar um vector<Categorias>, mas depois de ler o plano que ela sugeriu, constatei que seria melhor usar um map<string, Categorias> pois evitaria alguns gargalos que o sistema poderia ter, como por exemplo, problemas com duplicidade, ordenação e afins. Por isso, solicitei a troca. Além disso, durante a implementação das etapas, constatei que ao realizar os testes com as entradas do usuário, o sistema, ao selecionar a opção 03 do menu, correspondente ao registro de gasto, permitia que o usuário inserisse todos os valores de todos os parâmetros ao invés de informar que não era possivel realizar o registro pq não havia nenhuma categoria cadastrada. A ideia seria alertar sobre o erro assim que ele enviasse o valor e não esperar para avisar o erro no final de toda a inserção.

## Evolução (unidade 3)
### Arquivo
*- O que pedi à IA:* Pedi uma classe para cuidar do arquivo de texto, com um método para salvar e outro para carregar a `Carteira` em `dados.txt`.

*- O que encontrei ao ler o código (ela fez o que eu pedi? algo veio diferente?):* A IA fez o que eu pedi e criou `Arquivo.hpp` e `Arquivo.cpp` com `salvar` e `carregar`. Alguns pontos que vieram diferentes do que eu pedi e mais tarde tive que corrigir foram em relação aos valores, na unidade 2 eu usava o `setprecision(2)`, isto é um número como `0.001` virava `0.00`e o arquivo era recusado ao carregar; outro ponto era que o sistema escrevia direto no `dados.txt`, então uma falha no meio podia estragar o arquivo. Depois ajustamos para salvar com mais precisão e escrever primeiro num `.tmp`,trocando só no final.

### Exceções
*- O que pedi à IA:* No sistema anterior eu usava um tratamento de erro diferente mas diferia do que a atividade solicitava, então, pedi para trocar as validações por exceções, usando `invalid_argument` nas classes, `runtime_error`no arquivo, com `try`/`catch`só na `main.cpp`.

*- O que encontrei ao ler o código (onde lança, onde trata, o que o usuário vê):*  A `Carteira` lança `invalid_argument` quando o nome está vazio, o limite/valor/data é inválido, a categoria não existe ou o id não é encontrado. O `Arquivo` lança `runtime_error` quando não consegue salvar, ler ou o arquivo está inválido. O `main.cpp` trata com `try`/`catch` e mostra `e.what()`; nos laços de leitura ele repete a pergunta. Se o arquivo de dados estiver inválido, o programa mostra o erro e sai sem sobrescrever. O usuário vê mensagens como "Valor inválido!" e "Categoria Inexistente!", não o programa quebrando.
  
### Revisão
*- O que a IA apontou, e os dois problemas que corrigi:* A IA apontou 14 problemas. Desse 14 corrigi o 1. Valor pequeno vira 0.00, quebra o carregamento e apaga os dados. Onde:
```                                                                                                   
     - src/Arquivo.cpp:36 grava o valor com setprecision(2).
     - src/Arquivo.cpp:122 rejeita valor <= 0.0 ao carregar.
     - Um gasto de 0.001 é aceito, mas salvo como 0.00. Na execução seguinte, carregar lança "Arquivo de dados inválido"; src/main.cpp:506-510 começa vazio e src/main.cpp:554-558 grava por cima.
        Reproduzi: cadastrei 0.001, saí, abri de novo e perdi categoria e gasto.
     - O mesmo arredondamento acontece com o limite em src/Arquivo.cpp:28.
     - Sugestão: salvar com precisão suficiente (ex.: setprecision(15)) ou arredondar para 2 casas já no cadastro.
```
Além desse erro, corrigi também o 8. find(...)->second sem conferir. Onde:
```
     - src/main.cpp:132-135: achou e totais.find(...) são usados sem verificar end().
     - src/main.cpp:350-353: categorias.find(...)->second.
     - src/main.cpp:423-424: mesmo padrão.
     - Hoje as invariantes fazem achar, mas se o arquivo for editado à mão ou a normalização mudar, é comportamento indefinido (pode quebrar).
     - Sugestão: conferir != end() e lançar/tratar. 
```

*- Um problema que a IA apontou e eu não corrigi, e por quê (ou, se ela só acertou, uma coisa que ela errou):* Um problema que a IA sugeriu e eu decidi não acatar foi em relação ao erro 4. Os testes estão falhando pelo texto de saída. Onde:
```
     - src/main.cpp:544 imprime "Até logo!" (com acento).
     - testes/teste1.out:89, testes/teste2.out:129 e testes/teste3.out:97 esperam "Ate logo!" (sem acento).
     - Resultado atual: 0 de 3 testes passaram.
     - Sugestão: padronizar a mensagem no código ou nos .out.  
```
Não aceitei porquê achei que não seria necessário gastar a IA computacionalmente para tirar apenas um acento.
