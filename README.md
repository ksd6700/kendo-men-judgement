# kendo-men-judgement
子ども祭りでの出し物。剣道の面に仕込むteensy3.6のプログラムと回路図



Teensy 3.6
                ┌───────────────────┐
                │                   │
                │ 3.3V ─────┐       │
                │           │       │
                │           │       │
                │        ┌──▼──────┐│
                │        │AE-MICAMP││
                │        │ OPA344  ││
                │        │         ││
                │        │ VCC     ││
                │        │ GND─────┼────────── GND
                │        │ OUT─────┼────────── A1 (MIC)
                │        └─────────┘│
                │                   │
                │                   │
                │ A2 ───────────────┼─────┐
                │                   │     │
                │                   │   103可変抵抗
                │                   │     │
                │ 3.3V ─────────────┘     │
                │                         │
                │ GND ────────────────────┘
                │
                │ D2 ───────── LED＋
                │              LED－→330Ω→GND
                │
                │ DAC(A14)──────────── Audio Amp
                │                       │
                │ GND───────────────────┘
                │
                └───────────────────┘

A1の接続

A1には現在3つが接続されています。

A1
│
├── AE-MICAMP OUT
│
├── 1MΩ
│    │
│    └──── GND
│
└── 保護ダイオード
      │
      └──── GND

これはそのままでOKです。

以前の圧電素子用の

1MΩ
保護ダイオード

はマイクを使う場合でも悪さはしません。

AE-MICAMP
AE-MICAMP

VCC → Teensy 3.3V

GND → Teensy GND

OUT → Teensy A1
可変抵抗(103)
3.3V
 │
 ├────103────┐
 │           │
 │         中央端子
 │           │
 │          A2
 │           │
 └───────────┤
             │
            GND

これでA2が0〜1023になります。

DAC
Teensy DAC(A14)
      │
      ├──── アンプ入力
      │
     GND───アンプGND

      
Built-in SD（SDカード）
men1.wav
men2.wav
men3.wav
yaru1.wav
yaru2.wav
yaru3.wav
yaru4.wav
yaru5.wav
yaru6.wav


##👍 おすすめ最終設定（実戦向け）
int threshold = map(
    analogRead(SENS),
    0,
    1023,
    200,   // 最低
    850    // 最大
);


##👇今後、もし次やるなら追加したい機能
「体育館ノイズに自動適応する閾値（オートゲイン制御）」
