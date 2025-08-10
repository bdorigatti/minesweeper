#include <iostream>     // Para entrada e saída (cin, cout)
#include <vector>       // Para usar vetores (vetores 2D para o tabuleiro)
#include <cstdlib>      // Para funções como rand() e srand()
#include <ctime>        // Para pegar o tempo atual e gerar sementes aleatórias

using namespace std;

// Variáveis globais para o jogo
int tamanho;                               // Tamanho do tabuleiro (tamanho x tamanho)
int numMinas;                              // Número total de minas no tabuleiro
vector<vector<int>> tabuleiro;            // Matriz de inteiros: -1 para minas, 0~8 para quant. de minas ao redor
vector<vector<bool>> revelado;            // Matriz booleana que marca se uma célula foi revelada ou não

// Função para retornar o número com cor ANSI, para melhorar a aparência no terminal
string corNumero(int n) {
    switch (n) {
        case 1: return "\033[34m1\033[0m"; // Azul
        case 2: return "\033[32m2\033[0m"; // Verde
        case 3: return "\033[31m3\033[0m"; // Vermelho
        case 4: return "\033[35m4\033[0m"; // Roxo
        case 5: return "\033[33m5\033[0m"; // Amarelo
        case 6: return "\033[36m6\033[0m"; // Ciano
        case 7: return "\033[90m7\033[0m"; // Cinza escuro
        case 8: return "\033[91m8\033[0m"; // Vermelho claro
        default: return "0";               // Cor padrão para 0
    }
}

// Inicializa o tabuleiro com minas e números
void inicializarTabuleiro() {
    // Cria um tabuleiro de tamanho x tamanho preenchido com zeros
    tabuleiro.assign(tamanho, vector<int>(tamanho, 0));
    // Cria a matriz de revelado preenchida com false (nenhuma célula revelada no início)
    revelado.assign(tamanho, vector<bool>(tamanho, false));

    // Gera minas aleatoriamente
    int minas = 0;
    while (minas < numMinas) {
        int l = rand() % tamanho, c = rand() % tamanho; // Escolhe uma posição aleatória
        if (tabuleiro[l][c] != -1) {                    // Se ainda não tem mina nessa posição
            tabuleiro[l][c] = -1;                       // Coloca uma mina (-1)
            minas++;                                    // Conta a mina colocada
        }
    }

    // Calcula os números das células baseados nas minas ao redor
    for (int i = 0; i < tamanho; i++) {
        for (int j = 0; j < tamanho; j++) {
            if (tabuleiro[i][j] == -1) continue; // Pula se for mina
            int count = 0;
            // Verifica as 8 posições ao redor
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int ni = i + dx, nj = j + dy;
                    // Se a posição estiver dentro dos limites e for mina, conta
                    if (ni >= 0 && ni < tamanho && nj >= 0 && nj < tamanho && tabuleiro[ni][nj] == -1)
                        count++;
                }
            }
            tabuleiro[i][j] = count; // Atribui o número de minas ao redor
        }
    }
}

// Imprime o tabuleiro na tela
// Se mostrarTudo == true, mostra todas as minas no final do jogo
void imprimirTabuleiro(bool mostrarTudo = false) {
    cout << "\n    ";
    // Imprime os índices das colunas
    for (int j = 0; j < tamanho; j++) cout << " " << j << " ";
    cout << "\n   +" << string(tamanho * 3, '-') << "+\n";

    // Imprime cada linha
    for (int i = 0; i < tamanho; i++) {
        cout << " " << i << " |"; // Índice da linha
        for (int j = 0; j < tamanho; j++) {
            if (mostrarTudo && tabuleiro[i][j] == -1)      // Mostra todas as minas se game over
                cout << " \033[91m*\033[0m ";
            else if (!revelado[i][j])                      // Se não foi revelado ainda, mostra X
                cout << " \033[90mX\033[0m ";
            else if (tabuleiro[i][j] == -1)                // Se foi revelado e é mina
                cout << " \033[91m*\033[0m ";
            else                                            // Se foi revelado e é número
                cout << " " << corNumero(tabuleiro[i][j]) << " ";
        }
        cout << "|\n";
    }

    cout << "   +" << string(tamanho * 3, '-') << "+\n";
}

// Revela uma célula e as vizinhas se ela for 0 (efeito cascata)
void revelarCelulas(int l, int c) {
    // Se estiver fora dos limites ou já revelado, sai
    if (l < 0 || l >= tamanho || c < 0 || c >= tamanho || revelado[l][c]) return;

    revelado[l][c] = true; // Marca como revelado

    // Se for 0, revela as vizinhas também (recursão)
    if (tabuleiro[l][c] == 0) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx || dy) // Evita revelar a própria célula de novo
                    revelarCelulas(l + dx, c + dy);
            }
        }
    }
}

// Verifica se o jogador venceu (todas as células sem mina foram reveladas)
bool verificarVitoria() {
    for (int i = 0; i < tamanho; i++)
        for (int j = 0; j < tamanho; j++)
            if (tabuleiro[i][j] != -1 && !revelado[i][j])
                return false; // Se há célula não revelada que não é mina, ainda não venceu
    return true; // Venceu se todas as células sem mina foram reveladas
}

// Função principal de controle do jogo
void jogar() {
    cout << "Escolha o tamanho do tabuleiro (mínimo 5): ";
    cin >> tamanho;
    if (tamanho < 5) tamanho = 5; // Garante tamanho mínimo

    numMinas = tamanho * tamanho / 6; // Define número de minas proporcional ao tamanho

    inicializarTabuleiro(); // Prepara o tabuleiro

    // Loop principal do jogo
    while (true) {
        imprimirTabuleiro(); // Mostra o tabuleiro
        int l, c;
        cout << "\nDigite linha (0-" << tamanho - 1 << "): "; cin >> l;
        cout << "Digite coluna (0-" << tamanho - 1 << "): "; cin >> c;

        // Valida coordenadas
        if (l < 0 || l >= tamanho || c < 0 || c >= tamanho) {
            cout << "Coordenadas inválidas!\n";
            continue;
        }

        // Se o jogador escolher uma mina
        if (tabuleiro[l][c] == -1) {
            cout << "\n💥 Você pisou em uma mina! Fim de jogo.\n";
            imprimirTabuleiro(true); // Mostra todas as minas
            break;
        }

        revelarCelulas(l, c); // Revela a célula e vizinhos se for 0

        // Verifica se o jogador ganhou
        if (verificarVitoria()) {
            cout << "\n🎉 Parabéns! Você venceu!\n";
            imprimirTabuleiro(true); // Mostra tudo no final
            break;
        }
    }
}

// Função principal do programa
int main() {
    srand(time(0)); // Semente para gerar números aleatórios diferentes a cada execução
    char jogarNovamente;
    do {
        jogar(); // Inicia um jogo
        cout << "\nDeseja jogar novamente? (s/n): ";
        cin >> jogarNovamente;
    } while (jogarNovamente == 's' || jogarNovamente == 'S'); // Permite jogar de novo
    cout << "\nObrigado por jogar! Até logo.\n";
    return 0;
}