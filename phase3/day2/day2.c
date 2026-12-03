受信した1byte分の通信データを格納する
変数を宣言してください。

変数名：rxData

データ型を選んだ理由も説明してください。

解答：
uint8_t rxData;
理由は1byteは8bitなので8で、unsignedの0から255の256通りで整数で表し、人間にはわかりやすいので。



======================================================================================



受信データの配列の要素数を管理する
変数を宣言してください。

変数名：length

データ型を選んだ理由も説明してください。

解答：
size_t length;
理由はsizeof()で測り、それを受け取る変数はsize_tだから



======================================================================================



ミリ秒単位の模擬時刻を管理する
変数を宣言してください。

変数名：currentTime

データ型を選んだ理由も説明してください。

解答：
uint32_t currentTime;
理由は8でも16でも32でもいいらしいが。32にしたのは16だと約65秒で終わり、今回作るだけなら16でいいが。拡張性も考えて32にすることで約50日くらいの時間を管理することが出来るから。



======================================================================================



ビット数： 何通りの値を表現できるかを決める（2のビット数乗）。

最大値： 0を含むため、値の種類の総数から1を引く。

時間分解能： 整数の1を1秒、0.1秒、0.001秒など、どれだけの時間として扱うかを決める。

最大管理時間： 最大値と時間分解能によって決まる。


======================================================================================


通信仕様で16bitと定められている
符号なしのセンサー測定値を格納する
変数を宣言してください。

変数名：sensorValue

データ型を選んだ理由も説明してください。

解答：
uint16_t sensorValue;
理由は符号なしなのでuintで16bitなので16


======================================================================================



# Day2 ステップ1｜第2問（コード読解）

## プログラム

```c
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void printData(const uint8_t *p, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        printf("%02X\n", (unsigned int)p[i]);
    }
}

int main(void)
{
    uint8_t rx[] = {0x12, 0x00, 0x34, 0xFF};

    size_t length = sizeof(rx) / sizeof(rx[0]);

    printData(rx, length);

    return 0;
}
```

## 問題

上記のプログラムを読み、以下の内容を答えてください。

解答：

① lengthに格納される値
4

② プログラムの実行結果
12
00
34
FF

③ printData関数にlengthを渡している理由
配列をすべて取得する為に配列の要素数を渡している。

④ const uint8_t *p のconstを付けている理由
値を変更させない為


======================================================================================



# 第2問（類題）

## プログラム

```c
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

void printData(const uint8_t *p, size_t length)
{
    for (size_t i = 0; i < length; i++) {
        printf("%02X\n", (unsigned int)p[i]);
    }
}

int main(void)
{
    uint8_t rx[] = {0x05, 0xAB, 0x00, 0x09, 0xF1};

    size_t length = sizeof(rx) / sizeof(rx[0]);

    printData(rx, length);

    return 0;
}
```

## 問題

解答：

① lengthに格納される値を答えてください。
5

② プログラムの実行結果を答えてください。
05
AB
00
09
F1

③ printData関数にlengthを渡している理由を
  説明してください。
  配列の要素を1つずつ見るために配列の要素数を渡している。

④ const uint8_t *p のconstを付けている理由を
  説明してください。
  値を変更できないようにするため


======================================================================================



【課題】
配列の指定位置から、安全に通信データを
読み出すプログラムを作成してください。

【仕様】

① main関数で以下の配列を宣言する。

   uint8_t rx[] = {0x12, 0x00, 0xFF};

② 配列の要素数を取得する。

③ readByteという関数を作成する。

   引数：
   ・読み取り専用の配列の先頭アドレス
   ・配列の要素数（count）
   ・読み出したい位置（index）

   戻り値：
   ・指定位置が配列の範囲内なら、その要素の値
   ・指定位置が配列の範囲外なら、-1

④ main関数からreadByte関数を3回呼び出す。

   指定する添字：1、2、3

⑤ 戻り値をそれぞれ10進数で表示する。

【条件】
・適切なデータ型を使用する。
・配列の範囲外にはアクセスしない。
・有効な配列の先頭アドレスが渡されるものとする。


#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int readByte(const uint8_t *p, size_t count, size_t index);

int main(void)
{
  uint8_t rx[] = {0x12, 0x00, 0xFF};

  size_t count = sizeof(rx) / sizeof(rx[0]);

  int result;

  size_t index = 1;
  result = readByte(rx, count, index);
  printf("%d\n", result);

  index = 2;
  result = readByte(rx, count, index);
  printf("%d\n", result);


  index = 3;
  result = readByte(rx, count, index);
  printf("%d\n", result);

  return 0;
}

int readByte(const uint8_t *p, size_t count, size_t index)
{

    if (index >= count) {
      return -1;
    } else {
      return p[index];
    }

}



======================================================================================



【課題】
配列の指定位置から、安全に通信データを
読み出すプログラムを作成してください。

【仕様】

① main関数で以下の配列を宣言する。

   uint8_t data[] = {0x05, 0xAB, 0x00, 0xFF};

② 配列の要素数を取得する。

③ getByteという関数を作成する。

   引数：
   ・読み取り専用の配列の先頭アドレス
   ・配列の要素数（count）
   ・読み出したい位置（index）

   戻り値：
   ・指定位置が配列の範囲内なら、その要素の値
   ・指定位置が配列の範囲外なら、-1

④ main関数からgetByte関数を4回呼び出す。

   指定する添字：0、2、3、4

⑤ 戻り値をそれぞれ10進数で表示する。

【条件】
・適切なデータ型を使用する。
・配列の範囲外にはアクセスしない。
・有効な配列の先頭アドレスが渡されるものとする。



#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int getByte(const uint8_t *p, size_t count, size_t index);

int main(void)
{
  uint8_t data[] = {0x05, 0xAB, 0x00, 0xFF};

  size_t count = sizeof(data) / sizeof(data[0]);

  size_t index = 0;

  int result;

  result = getByte(data, count, index);
  printf("%d\n", result);

  index = 2;
  result = getByte(data, count, index);
  printf("%d\n", result);

  index = 3;
  result = getByte(data, count, index);
  printf("%d\n", result);

  index = 4;
  result = getByte(data, count, index);
  printf("%d\n", result);

  return 0;
}


int getByte(const uint8_t *p, size_t count, size_t index)
{
  if (index >= count) {
    return -1;
  } else {
    return p[index];
  }
}


----------------------------------------------------------------



#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int getByte(const uint8_t *p, size_t count, size_t index);

int main(void)
{
  uint8_t data[] = {0x05, 0xAB, 0x00, 0xFF};

  size_t count = sizeof(data) / sizeof(data[0]);

  size_t index;

  int result;

  for (size_t i = 0; i <= count; i++) {

    index = i;

    if (index != 1) {

      result = getByte(data, count, index);

      printf("%d\n", result);

    }
  }

  return 0;
}


int getByte(const uint8_t *p, size_t count, size_t index)
{
  if (index >= count) {
    return -1;
  } else {
    return p[index];
  }
}



=======================================================================================================



【課題】
配列の指定位置から、安全に通信データを
読み出すプログラムを作成してください。

【仕様】

① main関数で以下の配列を宣言する。

   uint8_t rx[] = {0x08, 0x00, 0xA2, 0xFF, 0x15};

② 配列の要素数を取得する。

③ readDataという関数を作成する。

   引数：
   ・読み取り専用の配列の先頭アドレス
   ・配列の要素数（count）
   ・読み出したい位置（index）

   戻り値：
   ・指定位置が範囲内なら、その要素の値
   ・指定位置が範囲外なら、-1

④ main関数からreadData関数を5回呼び出す。

   指定する添字：0、1、3、4、5

⑤ 戻り値をそれぞれ10進数で表示する。

【条件】
・適切なデータ型を使用する。
・配列の範囲外にはアクセスしない。
・有効な配列の先頭アドレスが渡されるものとする。
・for文を使用してもよい。


#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int readData(const uint8_t *p, size_t count, size_t index);

int main(void)
{
  uint8_t rx[] = {0x08, 0x00, 0xA2, 0xFF, 0x15};

  size_t count = sizeof(rx) / sizeof(rx[0]);

  size_t index = 0;

  int answer;

  for (size_t i = 0; i <= count; i++) {

    index = i;

    if (index != 2) {

      answer = readData(rx, count, index);

      printf("%d\n", answer);

    }
  }

  return 0;
}


int readData(const uint8_t *p, size_t count, size_t index)
{
  if (index >= count) {
    return -1;
  } else {
    return p[index];
  }
}