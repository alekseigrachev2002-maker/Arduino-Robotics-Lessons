constexpr uint8_t IN1 = 11;  // пины левого мотора, ШИМ
constexpr uint8_t IN2 = 6;
constexpr uint8_t IN3 = 5;  // пины правого мотора, ШИМ
constexpr uint8_t IN4 = 3;

constexpr uint8_t LEFT_SENS = A0;   // пин левого датчика линии
constexpr uint8_t RIGHT_SENS = A1;  // пин правого датчика линии

constexpr uint8_t TRIG = 12;  // цифровые пины HC-SR04: в этом курсе TRIG — D12, ECHO — D13
constexpr uint8_t ECHO = 13;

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

void followLine() {
  const int16_t speed = 150;
  const float kp = 0.18;
  const float kd = 1.0;
  const float ki = 0.002;
  static int16_t errOld = 0;    // ошибка на предыдущем шаге
  static float integral = 0.0;  // сумма ошибок с начала заезда

  // Ошибка положения: показание левого датчика минус показание правого.
  int16_t err = analogRead(LEFT_SENS) - analogRead(RIGHT_SENS);

  // Для Д-составляющей находим изменение ошибки, для И-составляющей накапливаем сумму.
  int16_t dErr = err - errOld;
  errOld = err;
  integral = integral + err;
  integral = constrain(integral, -25000.0, 25000.0);  // предел при ki = 0.002

  // Управляющее воздействие складывается из трех составляющих: П, И и Д.
  float control = kp * err + ki * integral + kd * dErr;
  // motors() ограничивает команды обоих моторов диапазоном от -255 до 255.
  motors(speed + control, speed - control);
  delay(10);
}

uint16_t crossRoad() {
  const int16_t threshold = 500;
  static uint16_t count = 0;
  bool isCross = analogRead(LEFT_SENS) < threshold && analogRead(RIGHT_SENS) < threshold;
  static bool wasCross = isCross;  // стартовую отметку не считаем въездом

  if (isCross && !wasCross) {
    count = count + 1;
  }
  wasCross = isCross;
  return count;
}

float distanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  uint32_t duration = pulseIn(ECHO, HIGH, 30000);  // длительность эха в мкс
  return duration * 343.0 / (2.0 * 10000.0);
}

void setup() {
  pinMode(IN1, OUTPUT);  // настраиваем пины управления моторами как выходы
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);  // TRIG — запускаем измерение
  pinMode(ECHO, INPUT);   // ECHO — принимаем импульс эха

  Serial.begin(9600);  // задаем скорость обмена с монитором порта
}

void loop() {
  // TODO 1: подберите порог обнаружения кубика на неподвижном роботе.
  Serial.println(distanceCm());
  delay(100);

  // TODO 2: вместо диагностики вызывайте followLine() и crossRoad(). Остановитесь на первом X.
  // TODO 3: на X проверьте дальномером три направления, выберите ветвь и вернитесь на линию.
  // TODO 4: после выезда с X остановитесь на первом новом перекрестке для левой ветви, на третьем — для остальных.
  // TODO 5: проверьте одну программу в трех заездах: с кубиком слева, с кубиком справа и без кубика.
}
