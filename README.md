# Otimização de Algoritmos por Inteligência Artificial nos Desafios do Beecrowd

Este repositório contém os códigos-fonte, dados e scripts utilizados no trabalho empírico "Otimização de Algoritmos por Inteligência Artificial: Uma Comparação entre Qwen, Gemini Pro e GitHub Copilot nos Desafios de Performance do Beecrowd". O estudo foi desenvolvido como requisito da disciplina de Engenharia de Software III.

## 📊 Sobre o Projeto

O objetivo deste estudo empírico é analisar e comparar a eficiência técnica de diferentes Modelos de Linguagem de Grande Escala (LLMs) na refatoração de códigos-fonte. O experimento focou em algoritmos C++ de Estruturas de Dados (Módulo 4 do Beecrowd), mensurando a capacidade de cada ferramenta em otimizar o tempo de execução e reduzir a complexidade sem quebrar a lógica do sistema.

**Modelos Avaliados:**
* Gemini Pro
* GitHub Copilot
* Qwen

**Métricas Analisadas:**
* Tempo de execução (ms) no juiz online.
* Tamanho do código (Bytes).
* Complexidade Ciclomática (via biblioteca `lizard`).
* Taxa de Falhas Críticas (Erros de Compilação/Lógica).

---

## 🔗 Fonte dos Dados (Créditos)

Os 20 algoritmos originais utilizados como base para este experimento foram extraídos do repositório mantido por **[IvanIsCoding](https://github.com/IvanIsCoding)**. 

A mineração foi realizada sobre resoluções de problemas previamente submetidas e aceitas pela plataforma Beecrowd, garantindo que os modelos de IA trabalhassem sobre uma base funcional e rigorosamente validada.

* **Repositório Base:** [IvanIsCoding/CompetitiveProgramming](https://github.com/IvanIsCoding/CompetitiveProgramming/tree/master/beecrowd)
