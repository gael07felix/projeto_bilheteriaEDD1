#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <sstream>
using namespace std;

const int FILEIRAS = 15;
const int POLTRONAS = 40;

// Função para ler número inteiro válido
int lerNumero(string mensagem, int min, int max) {
    string entrada;
    int valor;

    while (true) {
        cout << mensagem;
        cin >> entrada;

        bool valido = true;

        // Verifica se todos os caracteres são dígitos
        for (int i = 0; i < entrada.length(); i++) {
            if (!isdigit(entrada[i])) {
                valido = false;
                break;
            }
        }

        if (!valido) {
            cout << "Entrada invalida! Digite apenas numeros inteiros.\n";
            continue;
        }

        stringstream ss(entrada);
        ss >> valor;

        if (valor < min || valor > max) {
            cout << "Valor fora do intervalo permitido!\n";
        } else {
            return valor;
        }
    }
}

// Função para calcular preço
float calcularPreco(int fileira) {
    if (fileira >= 1 && fileira <= 5)
        return 50.0;
    else if (fileira >= 6 && fileira <= 10)
        return 30.0;
    else
        return 15.0;
}

int main() {
    int teatro[FILEIRAS][POLTRONAS] = {0};
    int opcao;

    do {
        cout << "\n--- BILHETERIA ---\n";
        cout << "0 - Finalizar\n";
        cout << "1 - Reservar poltrona\n";
        cout << "2 - Mapa de ocupacao\n";
        cout << "3 - Faturamento\n";

        opcao = lerNumero("Escolha: ", 0, 3);

        switch (opcao) {

            case 1: {
                int fileira, poltrona;

                fileira = lerNumero("Digite a fileira (1 a 15): ", 1, 15);
                poltrona = lerNumero("Digite a poltrona (1 a 40): ", 1, 40);

                if (teatro[fileira - 1][poltrona - 1] == 0) {

                    cout << "Preco: R$ " << fixed << setprecision(2)
                         << calcularPreco(fileira) << endl;

                    char confirm;
                    cout << "Confirmar reserva? (s/n): ";
                    cin >> confirm;

                    if (confirm == 's' || confirm == 'S') {
                        teatro[fileira - 1][poltrona - 1] = 1;
                        cout << "Reserva realizada com sucesso!\n";
                    } else {
                        cout << "Reserva cancelada.\n";
                    }

                } else {
                    cout << "Erro: lugar ja ocupado!\n";
                }
                break;
            }

            case 2: {
                cout << "\nMapa de Ocupacao:\n\n";

                for (int i = 0; i < FILEIRAS; i++) {
                    cout << "Fileira " << setw(2) << i + 1 << ": ";
                    for (int j = 0; j < POLTRONAS; j++) {
                        if (teatro[i][j] == 0)
                            cout << ". ";
                        else
                            cout << "# ";
                    }
                    cout << endl;
                }

                cout << "\nLegenda: . = vazio | # = ocupado\n";
                break;
            }

            case 3: {
                int ocupados = 0;
                float total = 0;

                for (int i = 0; i < FILEIRAS; i++) {
                    for (int j = 0; j < POLTRONAS; j++) {
                        if (teatro[i][j] == 1) {
                            ocupados++;
                            total += calcularPreco(i + 1);
                        }
                    }
                }

                cout << "\nQtde de lugares ocupados: " << ocupados << endl;
                cout << "Valor da bilheteria: R$ "
                     << fixed << setprecision(2) << total << endl;

                break;
            }

            case 0:
                cout << "Encerrando sistema...\n";
                break;

            default:
                cout << "Opcao invalida!\n";
        }

    } while (opcao != 0);

    return 0;
}