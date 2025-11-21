#include <Servo.h>

// 超音波センサーのピン設定
const int trigPin = 9;
const int echoPin = 10;

// サーボモーターオブジェクトの作成
Servo myServo;
const int servoPin = 6;

// 障害物と見なす最小距離 (cm)
const int OBSTACLE_DISTANCE = 20;

void setup() {
  // ピンモード設定
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // シリアル通信の開始
  Serial.begin(9600);

  // サーボモーターをピンに接続し、初期位置 (中央: 90度) に設定
  myServo.attach(servoPin);
  myServo.write(90); 
  delay(1000); 
}

void loop() {
  // 距離を計測する関数を呼び出す
  long distance = measureDistance();

  // シリアルモニターに距離を表示
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 障害物回避のロジック
  if (distance < OBSTACLE_DISTANCE) {
    Serial.println("!!! OBSTACLE DETECTED - EVADING !!!");
    // 障害物が近すぎる場合、回避アクションを実行
    evadeObstacle();
  } else {
    // 障害物がない場合、通常の動作を継続 (この例では何もしない)
    // ここにロボットの「前進」などのコードが入る
    Serial.println("Path clear. Continuing.");
    myServo.write(90); // サーボを中央に戻す
    delay(100);
  }
  
  delay(500); // メインループの頻度を調整
}

// 距離を計測する関数 (超音波センサー)
long measureDistance() {
  // TrigピンをLOWにして安定させる
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // TrigピンにHIGHを10μs出力し、音波を発射
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Echoピンのパルス幅を計測
  long duration = pulseIn(echoPin, HIGH);
  
  // パルス幅を距離 (cm) に変換
  // 音速は約 340m/s = 0.034 cm/μs
  // 距離 = (時間 * 音速) / 2 (往復のため)
  long distanceCm = duration * 0.034 / 2;
  
  return distanceCm;
}

// 障害物回避のアクションを実行する関数
void evadeObstacle() {
  // サーボを左右にスキャンして回避方向を探すイメージ
  // 左へ (0度)
  myServo.write(0);
  delay(500);
  
  // 右へ (180度)
  myServo.write(180);
  delay(500);
  
  // 中央に戻す (90度)
  myServo.write(90);
  delay(500);

  // 実際には、左右の距離を計測してより遠い方向に進路を変更するロジックが必要になります
}