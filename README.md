# 🌳 Árvore AVL em C++ com Visualização Gráfica (Graphviz)

Implementação completa de uma **Árvore AVL** em C++ desenvolvida para fins acadêmicos e de estruturação de dados. O programa faz o auto-balanceamento automático dos nós a cada inserção, exibe a estrutura de forma limpa no terminal (em visão horizontal) e exporta um arquivo `.dot` para visualização gráfica profissional.

---

## 🚀 Funcionalidades

* **Auto-balanceamento AVL:** Rotações à Direita, à Esquerda, Dupla à Direita e Dupla à Esquerda implementadas para garantir a eficiência $O(\log n)$.
* **Visualização Horizontal no Terminal:** Exibe a árvore deitada de forma hierárquica, facilitando a leitura rápida dos ramos.
* **Busca Interativa com Zoom:** Permite procurar números na árvore mostrando o caminho percorrido e exibindo um "zoom" detalhado do nó encontrado e seus vizinhos imediatos.
* **Exportação para Graphviz (.dot):** Gera automaticamente um arquivo estruturado para renderização gráfica em formato de nós e setas.

---

## 🛠️ Pré-requisitos

Para compilar e executar este projeto localmente, você vai precisar de:
* Um compilador de C++ instalado (como **GCC/G++** via MinGW no Windows ou nativo no Linux/macOS).
* O Visual Studio Code (opcional, mas recomendado).
* O **Graphviz** instalado (opcional, apenas para renderizar o arquivo `.dot` gerado).

---

## 💻 Como Utilizar (Passo a Passo)

### 1. Clonar o repositório ou baixar o código
Coloque o arquivo `Arvore_BInaria.cpp` numa pasta dedicada no seu computador.

### 2. Compilar o Código
Abra o terminal na pasta onde está o arquivo e execute o comando de compilação do G++:

```bash
g++ Arvore_BInaria.cpp -o arvore.exe
```

### 3. Executar o Programa
No Windows:

```bash
.\arvore.exe
```

No Linux/macOS (compilando sem a extensão `.exe`):

```bash
g++ Arvore_BInaria.cpp -o arvore
./arvore
```

### 4. Renderizar o Grafo (Graphviz)
Após a execução, o programa gera o arquivo `arvore_avl.dot` com a estrutura da árvore. Para transformá-lo em imagem:

```bash
dot -Tpng arvore_avl.dot -o arvore.png
```
