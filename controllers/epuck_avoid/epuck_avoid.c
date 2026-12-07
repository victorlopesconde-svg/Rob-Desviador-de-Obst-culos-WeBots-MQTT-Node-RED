#include <webots/robot.h>
#include <webots/distance_sensor.h>
#include <webots/motor.h>
#include <stdio.h>

#define PASSO_DE_TEMPO 64       // de quanto em quanto tempo (ms simulados) o robô pensa de novo
#define VELOCIDADE_MAXIMA 6.28  // velocidade máxima real do motor do e-puck 
#define LIMITE_DISTANCIA 80     // valor quando o obstáculo estiver por pertp

int main(int argc, char **argv) {
  wb_robot_init();

  // 8 sensores de distância do e-puck (robô)
  WbDeviceTag sensores[8];
  char nomesSensores[8][4] = {"ps0", "ps1", "ps2", "ps3", "ps4", "ps5", "ps6", "ps7"};

  for (int i = 0; i < 8; i++) {
    sensores[i] = wb_robot_get_device(nomesSensores[i]);
    wb_distance_sensor_enable(sensores[i], PASSO_DE_TEMPO);
  }

  // Motores das Rodas
  WbDeviceTag motor_esquerdo = wb_robot_get_device("left wheel motor");
  WbDeviceTag motor_direito = wb_robot_get_device("right wheel motor");

  // INFINITY = controlar velocidade contínua, em vez de girar até uma posição fixa
  wb_motor_set_position(motor_esquerdo, INFINITY);
  wb_motor_set_position(motor_direito, INFINITY);

  // Loop principal: roda a cada passo de simulação até o programa ser encerrado
  while (wb_robot_step(PASSO_DE_TEMPO) != -1) {

    // Lê só os dois sensores da frente: direita (sensor0) e esquerda (sensor7)
    double valor_sensor_direita = wb_distance_sensor_get_value(sensores[0]);
    double valor_sensor_esquerda = wb_distance_sensor_get_value(sensores[7]);

    // Verdadeiro se qualquer um dos dois sensores detectar algo perto
    int obstaculo_na_frente = (valor_sensor_direita > LIMITE_DISTANCIA) ||
                               (valor_sensor_esquerda > LIMITE_DISTANCIA);

    if (obstaculo_na_frente) {
      // Tem obstáculo: gira no próprio eixo (rodas em sentidos opostos)
      wb_motor_set_velocity(motor_esquerdo, 0.9 * VELOCIDADE_MAXIMA);
      wb_motor_set_velocity(motor_direito, -0.9 * VELOCIDADE_MAXIMA);
    } else {
      // Caminho livre: anda reto (as duas rodas na mesma velocidade)
      wb_motor_set_velocity(motor_esquerdo, 0.9 * VELOCIDADE_MAXIMA);
      wb_motor_set_velocity(motor_direito, 0.9 * VELOCIDADE_MAXIMA);
    }

    // Escreve o status atual num arquivo, para o script Python ler
    // 1 = obstáculo detectado | 0 = caminho livre
    FILE *arquivo_status = fopen("status.txt", "w");
    if (arquivo_status) {
      fprintf(arquivo_status, "%d\n", obstaculo_na_frente);
      fclose(arquivo_status);
    }
  }

  wb_robot_cleanup();
  return 0;
}