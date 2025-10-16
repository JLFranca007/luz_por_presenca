const int trigPin = 8;        // Pino TRIG do sensor ultrassônico
const int echoPin = 9;        // Pino ECHO do sensor ultrassônico
const int lampadaPin = 13;    // Pino da lâmpada (LED ou relé)

const int distanciaLimite = 50;  // Distância em cm para detectar presença

bool estadoLampada = false;
bool ultimaPresenca = false;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(lampadaPin, OUTPUT);
  digitalWrite(lampadaPin, LOW);

  Serial.begin(9600);
}

void loop() {
  long duracao;
  int distancia;

  // Emite pulso ultrassônico
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Lê o tempo de resposta
  duracao = pulseIn(echoPin, HIGH);

  // Calcula a distância em centímetros
  distancia = duracao * 0.034 / 2;

  Serial.print("Distância: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Verifica se há presença (distância abaixo do limite)
  bool presencaDetectada = (distancia > 0 && distancia <= distanciaLimite);

  // Se houve transição de "sem presença" para "com presença"
  if (presencaDetectada && !ultimaPresenca) {
    estadoLampada = !estadoLampada;  // Inverte o estado da lâmpada
    digitalWrite(lampadaPin, estadoLampada ? HIGH : LOW);
    Serial.println(estadoLampada ? "Lâmpada LIGADA" : "Lâmpada DESLIGADA");
    delay(300); // Debounce simples
  }

  ultimaPresenca = presencaDetectada;
  delay(100);  // Pequeno atraso para leitura estável
}
