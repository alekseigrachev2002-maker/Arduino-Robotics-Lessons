constexpr uint8_t IN1 = 11;  // пины левого мотора, ШИМ
constexpr uint8_t IN2 = 6;
constexpr uint8_t IN3 = 5;  // пины правого мотора, ШИМ
constexpr uint8_t IN4 = 3;

constexpr uint8_t LEFT_SENS = A0;   // пин левого датчика линии
constexpr uint8_t RIGHT_SENS = A1;  // пин правого датчика линии

void motors(int16_t speed1, int16_t speed2) {  // первый аргумент управляет левым мотором, второй — правым
  speed1 = constrain(speed1, -255, 255);       // ограничиваем команду диапазоном от -255 до 255
  speed2 = constrain(speed2, -255, 255);

  if (speed1 > 0) {  // подаем speed1 на пины первого мотора
    analogWrite(IN1, speed1);
    analogWrite(IN2, 0);
  } else {
    analogWrite(IN1, 0);
    analogWrite(IN2, -speed1);
  }

  if (speed2 > 0) {  // подаем speed2 на пины второго мотора
    analogWrite(IN3, speed2);
    analogWrite(IN4, 0);
  } else {
    analogWrite(IN3, 0);
    analogWrite(IN4, -speed2);
  }
}

void sensors() {
  int16_t left = analogRead(LEFT_SENS);
  int16_t right = analogRead(RIGHT_SENS);
  Serial.print(left);
  Serial.print(' ');
  Serial.print(right);
  Serial.print(' ');
  Serial.println(left - right);
  delay(10);
}

void followLine() {
  const int16_t speed = 150;
  const float kp = 0.0;  // TODO 3: при нулевом kd проверьте знак на поднятых колесах, найдите верхнюю границу kp на прямой и нижнюю на повороте.
  const float kd = 0.0;  // TODO 4: сохраните kp и подберите kd, чтобы погасить раскачку.
  static int16_t errOld = 0;  // ошибка на предыдущем шаге

  int16_t err = analogRead(LEFT_SENS) - analogRead(RIGHT_SENS);

  // Для Д-составляющей находим изменение ошибки за один шаг.
  int16_t dErr = err - errOld;
  errOld = err;  // запоминаем ошибку для следующего шага

  // Управляющее воздействие: поправку прибавляем к скорости левого колеса
  // и вычитаем из скорости правого.
  float control = kp * err + kd * dErr;
  motors(speed + control, speed - control);
  delay(10);
}

void setup() {
  pinMode(IN1, OUTPUT);  // настраиваем пины управления моторами как выходы
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);  // задаем скорость обмена с монитором порта
}

void loop() {
  sensors();        // TODO 1: измерьте L, R и их разность на белом и черном.
  // followLine();  // TODO 2: включите движение по линии. При нулевых коэффициентах проверьте команды колесам.
}
