# 🌳 Árvore AVL em C++ com Visualização Gráfica (Graphviz)

Implementação completa de uma **Árvore AVL** em C++ desenvolvida para fins acadêmicos e de estruturação de dados. O programa faz o auto-balanceamento automático dos nós a cada inserção, exibe a estrutura de forma limpa no terminal (em visão horizontal) e exporta um arquivo `.dot` para visualização gráfica profissional.

---

## 🚀 Funcionalidades

* **Auto-balanceamento AVL:** Rotações à Direita, à Esquerda, Dupla à Direita e Dupla à Esquerda implementadas para garantir a eficiência $O(\log n)$.
* **Visualização Horizontal no Terminal:** Exibe a árvore deitada de forma hierárquica, facilitando a leitura rápida dos ramos.
* **Busca Interativa com Zoom:** Permite procurar números na árvore mostrando o caminho percorrido e exibindo um "zoom" detalhado do nó encontrado e seus vizinhos imediatos.
* **Exportação para Graphviz (.dot):** Gera automaticamente um ficheiro estruturado para renderização gráfica em formato de nós e setas.

---

## 🛠️ Pré-requisitos

Para compilar e executar este projeto localmente, vais precisar de:
* Um compilador de C++ instalado (como **GCC/G++** via MinGW no Windows ou nativo no Linux/macOS).
* O Visual Studio Code (opcional, mas recomendado).

---

## 💻 Como Utilizar (Passo a Passo)

### 1. Clonar o repositório ou descarregar o código
Coloca o ficheiro `Arvore_BInaria.cpp` numa pasta dedicada no teu computador.

### 2. Compilar o Código
Abre o terminal na pasta onde está o ficheiro e executa o comando de compilação do G++:

```bash
g++ Arvore_BInaria.cpp -o arvore.exe