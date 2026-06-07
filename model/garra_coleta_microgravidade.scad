// Garra parametrica para braco robotico de coleta de amostras.
// Ajuste as variaveis abaixo para adaptar a peca ao seu servo 9g.

$fn = 48;

servo_largura = 23;
servo_altura = 24;
servo_profundidade = 12.5;
folga_servo = 0.8;

base_largura = 44;
base_comprimento = 34;
base_espessura = 4;

dedo_comprimento = 58;
dedo_largura = 8;
dedo_espessura = 5;
abertura_garra = 30;

gancho_comprimento = 18;  // comprimento da ponta do gancho
gancho_offset = 12;       // quanto o gancho curva para dentro (em direcao ao centro)

furo_parafuso = 2.3;
furo_eixo = 3.2;

module furo_passante(diametro, altura) {
  translate([0, 0, -1])
    cylinder(d = diametro, h = altura + 2);
}

module suporte_servo_9g() {
  difference() {
    union() {
      cube([base_largura, base_comprimento, base_espessura], center = true);

      translate([0, -3, base_espessura / 2 + servo_altura / 2])
        cube([
          servo_largura + 2 * folga_servo + 6,
          servo_profundidade + 2 * folga_servo + 6,
          servo_altura
        ], center = true);
    }

    translate([0, -3, base_espessura / 2 + servo_altura / 2])
      cube([
        servo_largura + 2 * folga_servo,
        servo_profundidade + 2 * folga_servo,
        servo_altura + 2
      ], center = true);

    for (x = [-16, 16]) {
      for (y = [-11, 11]) {
        translate([x, y, 0])
          furo_passante(furo_parafuso, base_espessura);
      }
    }
  }
}

module dedo_garra(lado = 1) {
  translate([lado * abertura_garra / 2, 17, base_espessura + 2])
    rotate([0, 0, lado * -10])
      difference() {
        union() {
          // Pivo base para o eixo do servo
          cylinder(r = 7, h = dedo_espessura, center = true);

          // Braco principal
          translate([0, dedo_comprimento / 2, 0])
            cube([dedo_largura, dedo_comprimento, dedo_espessura], center = true);

          // Gancho curvado para dentro: hull entre o final do braco e a ponta do gancho
          // lado negativo coloca o offset em direcao ao centro da garra
          hull() {
            translate([0, dedo_comprimento, 0])
              cylinder(r = dedo_largura / 2, h = dedo_espessura, center = true);
            translate([-lado * gancho_offset, dedo_comprimento + gancho_comprimento, 0])
              cylinder(r = dedo_largura / 2 - 1.5, h = dedo_espessura, center = true);
          }
        }

        // Furo do eixo de pivo
        furo_passante(furo_eixo, dedo_espessura);
      }
}

module garra_coleta() {
  color("silver") suporte_servo_9g();
  color("orange") dedo_garra(-1);
  color("orange") dedo_garra(1);
}

garra_coleta();
