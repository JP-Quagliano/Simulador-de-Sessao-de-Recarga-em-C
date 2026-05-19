#include <stdio.h>

#define POTENCIA_CARREGADOR 7.0
#define TARIFA_NORMAL 0.90
#define TARIFA_PICO 1.20
#define DESCONTO_ASSINANTE 0.15

int lerInteiro(const char mensagem[], int minimo, int maximo) {
    int valor;
    int leituraCorreta;

    do {
        printf("%s", mensagem);
        leituraCorreta = scanf("%d", &valor);

        if (leituraCorreta != 1) {
            printf("Entrada invalida. Digite apenas numeros.\n");
            while (getchar() != '\n');
        } else if (valor < minimo || valor > maximo) {
            printf("Valor invalido. Digite um numero entre %d e %d.\n", minimo, maximo);
        }
    } while (leituraCorreta != 1 || valor < minimo || valor > maximo);

    return valor;
}

void exibirMenuInicial() {
    printf("========================================\n");
    printf("     SIMULADOR DE SESSAO DE RECARGA     \n");
    printf("========================================\n");
    printf("Sistema executado via terminal.\n");
    printf("Potencia fixa do carregador: %.1f kW\n", POTENCIA_CARREGADOR);
    printf("----------------------------------------\n");
}

int lerTipoUsuario() {
    printf("Tipo de usuario:\n");
    printf("1 - Sem assinatura\n");
    printf("2 - Com assinatura\n");

    return lerInteiro("Escolha uma opcao: ", 1, 2);
}

double calcularTarifaBase(int hora) {
    if (hora >= 18 && hora <= 22) {
        return TARIFA_PICO;
    } else {
        return TARIFA_NORMAL;
    }
}

double aplicarRegraUsuario(double tarifaBase, int tipoUsuario) {
    double tarifaFinal;

    switch (tipoUsuario) {
        case 1:
            tarifaFinal = tarifaBase;
            break;
        case 2:
            tarifaFinal = tarifaBase * (1.0 - DESCONTO_ASSINANTE);
            break;
        default:
            tarifaFinal = tarifaBase;
            break;
    }

    return tarifaFinal;
}

void simularRecarga(int horaInicio, int tempoRecarga, int tipoUsuario,
                    double *energiaTotal, double *custoTotal) {
    int i;
    int horaAtual;
    double tarifaBase;
    double tarifaFinal;

    *energiaTotal = 0.0;
    *custoTotal = 0.0;

    printf("\nIniciando sessao de recarga...\n");
    printf("----------------------------------------\n");
    printf("Hora | Energia (kWh) | Tarifa | Custo\n");
    printf("----------------------------------------\n");

    for (i = 0; i < tempoRecarga; i++) {
        horaAtual = (horaInicio + i) % 24;
        tarifaBase = calcularTarifaBase(horaAtual);
        tarifaFinal = aplicarRegraUsuario(tarifaBase, tipoUsuario);

        *energiaTotal += POTENCIA_CARREGADOR;
        *custoTotal += POTENCIA_CARREGADOR * tarifaFinal;

        printf("%02d:00 | %13.2f | R$ %.2f | R$ %.2f\n",
               horaAtual,
               POTENCIA_CARREGADOR,
               tarifaFinal,
               POTENCIA_CARREGADOR * tarifaFinal);
    }

    printf("----------------------------------------\n");
    printf("Sessao finalizada.\n");
}

void exibirRelatorioFinal(int tipoUsuario, int horaInicio, int tempoRecarga,
                          double energiaTotal, double custoTotal) {
    int horaFim = (horaInicio + tempoRecarga) % 24;
    double custoMedio = custoTotal / energiaTotal;

    printf("\n========================================\n");
    printf("       RELATORIO FINAL DA RECARGA       \n");
    printf("========================================\n");

    if (tipoUsuario == 1) {
        printf("Tipo de usuario: Sem assinatura\n");
    } else {
        printf("Tipo de usuario: Com assinatura\n");
        printf("Desconto aplicado: %.0f%% sobre a tarifa\n", DESCONTO_ASSINANTE * 100);
    }

    printf("Hora de inicio: %02d:00\n", horaInicio);
    printf("Hora de fim: %02d:00\n", horaFim);
    printf("Tempo de recarga: %d hora(s)\n", tempoRecarga);
    printf("Potencia do carregador: %.1f kW\n", POTENCIA_CARREGADOR);
    printf("Energia consumida: %.2f kWh\n", energiaTotal);
    printf("Tarifa media aplicada: R$ %.2f por kWh\n", custoMedio);
    printf("Custo total da sessao: R$ %.2f\n", custoTotal);
    printf("========================================\n");
}

int main() {
    int tipoUsuario;
    int horaInicio;
    int tempoRecarga;
    double energiaTotal;
    double custoTotal;
    char novaSessao;

    do {
        exibirMenuInicial();

        tipoUsuario = lerTipoUsuario();
        horaInicio = lerInteiro("Hora de inicio da recarga (0 a 23): ", 0, 23);
        tempoRecarga = lerInteiro("Tempo de recarga em horas (1 a 24): ", 1, 24);

        simularRecarga(horaInicio, tempoRecarga, tipoUsuario, &energiaTotal, &custoTotal);
        exibirRelatorioFinal(tipoUsuario, horaInicio, tempoRecarga, energiaTotal, custoTotal);

        printf("\nDeseja simular outra sessao? (s/n): ");
        scanf(" %c", &novaSessao);
        printf("\n");

    } while (novaSessao == 's' || novaSessao == 'S');

    printf("Programa encerrado. Obrigado por utilizar o simulador.\n");

    return 0;
}
