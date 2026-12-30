【Day4：基本問題①】理解確認

■ テーマ
容量・有効長・入力長の区別

■ コード

uint8_t rx[16] = {0xA2, 0x00, 0xFF, 0xB1};

size_t capacity = 16;
size_t length = 4;
size_t input_len = 5;

■ 問題

1. capacity、length、input_len がそれぞれ
   何を表しているのか説明してください。
capacityはuint8_tの値が細大16個入るという事。
lengthは今回はuint8_tの値が4個入っているという事
input_lengthはこの配列に入るuint8_tの値が5つあるという事

2. rx[1] の値は 0x00 ですが、
   有効な通信データに含まれるか、
   理由とともに説明してください。
有効な通信データに含まれる。理由としては、配列上に何もない0x00ではなく、データとして受け取った0x00だから



=======================================================================================================



【Day4：理解確認 第2問】

受信データを保存するために、以下の空の
バッファを用意しました。

uint8_t rx[12] = {0};

size_t capacity = 12;
size_t length = 0;

以下の入力長について、書き込みを許可するか、
エラーとして拒否するか、理由とともに説明してください。

A. input_len = 0
B. input_len = 7
C. input_len = 12
D. input_len = 13

受信元のポインタは有効であり、
読み取りに必要なデータが存在するものとします。

今回はコードの作成は不要です。


A. input_len = 0 は書き込みを許可する
B. input_len = 7 は書き込みを許可する
C. input_len = 12 は書き込みを許可する
D. input_len = 13 は書き込みを許可しない。
理由は、まず配列の全体がuint8_tの値が12個入る。で、現状がlength = 0なので。何も入っていない = 12個あいている。
13は配列12個の部屋よりも多いため、書き込みを許可しない。



=======================================================================================================



【Day4：理解確認 第3問】

容量が16バイトの空の受信バッファがあります。

外部から受信データの先頭アドレスと
入力長が渡されます。

以下のA～Eについて、正常な入力として
受け付けるか、エラーとして拒否するか、
それぞれ理由とともに説明してください。

A. ポインタ：有効なアドレス
   入力長：8

B. ポインタ：NULL
   入力長：0

C. ポインタ：NULL
   入力長：5

D. ポインタ：有効なアドレス
   入力長：0

E. ポインタ：有効なアドレス
   入力長：17

有効なアドレスには、指定された入力長を
読み取れるだけの領域があるものとします。

今回はコードの作成は不要です。


A. ポインタ：有効なアドレス
   入力長：8
  正常な入力として受け取る。

B. ポインタ：NULL
   入力長：0
  正常な入力として受け取る。

C. ポインタ：NULL
   入力長：5
  エラーとして受け取る

D. ポインタ：有効なアドレス
   入力長：0
  正常な入力として受け取る

E. ポインタ：有効なアドレス
   入力長：17
  エラーとして受け取る

  Cに関しては読み取るデータが5個あるのに、ポインタがNULLである。NULLポインタを通じてデータを読み取ると未定義動作になる。
  Eに関しては受信バッファの容量？より多いので、エラーになる
  Bに関しては読み取るデータの個数が0なので、メモリアドレスを必要としない。



  =====================================================================================================



【Day4：理解確認 第3問・類題①】

容量が10バイトの空の受信バッファがあります。

以下の入力について、正常かエラーかを
理由とともに説明してください。

A. ポインタ：NULL
   入力長：0

B. ポインタ：NULL
   入力長：1

C. ポインタ：有効なアドレス
   入力長：10

D. ポインタ：有効なアドレス
   入力長：11

有効なアドレスには、指定された入力長を
読み取れるだけの領域があるものとします。



A. ポインタ：NULL
   入力長：0
  正常

B. ポインタ：NULL
   入力長：1
  エラー

C. ポインタ：有効なアドレス
   入力長：10
  正常

D. ポインタ：有効なアドレス
   入力長：11
  エラー

  Aに関しては配列に入れる値自体の数が0なのでメモリアドレス自体もないため、NULLでも大丈夫。
  Bに関しては入力される値自体が1つで、そのメモリアドレスが必要であるがNULLなのでエラーになる。
  Dに関しては受信バッファの容量が10なのに、受け取る値が11個であふれるので、エラーになる。



=======================================================================================================



【Day4：コード読解 第1問】

■ コード

#include <stdint.h>
#include <stddef.h>

int checkInput(const uint8_t *p, size_t input_len, size_t capacity)
{
    if (p == NULL && input_len > 0) {
        return -1;
    }

    if (input_len > capacity) {
        return -1;
    }

    return 0;
}

■ 呼び出し側

uint8_t data[10] = {0};

checkInput(data, 5, 8);   // A
checkInput(data, 8, 8);   // B
checkInput(data, 10, 8);  // C
checkInput(NULL, 0, 8);   // D
checkInput(NULL, 3, 8);   // E

■ 問題

1. A～Eそれぞれの戻り値と、
   その戻り値になる理由を説明してください。

checkInput(data, 5, 8);   // A
戻り値が0

checkInput(data, 8, 8);   // B
戻り値が0

checkInput(data, 10, 8);  // C
戻り値が-1
inputがcapaよりも大きいため

checkInput(NULL, 0, 8);   // D
戻り値が0

checkInput(NULL, 3, 8);   // E
戻り値が-1
ポインタがNULLであるし、0よりもinput lengthが大きいから。

2. この関数内では、ポインタが指している
   データの読み取りを行っているか、
   理由とともに説明してください。
行なっていない。
行なうなら、ポインタの中にあるメモリアドレスのメモリに保存されてある値にアクセスしないといけない。




=======================================================================================================



【Day4：コード読解 第2問】

#include <stdint.h>
#include <stddef.h>

int checkInput(const uint8_t *p,
               size_t input_len,
               size_t capacity)
{
    if (input_len > capacity) {
        return -1;
    }

    if (p == NULL && input_len > 0) {
        return -2;
    }

    return 0;
}

■ 呼び出し側

uint8_t data[20] = {0}; // 入力元
uint8_t rx[10] = {0};   // 受信先

checkInput(data, 7, 10);  // A
checkInput(data, 15, 10); // B
checkInput(NULL, 5, 10);  // C
checkInput(NULL, 0, 10);  // D
checkInput(NULL, 15, 10); // E

■ 問題

1. A～Eそれぞれの戻り値と、
   その戻り値になる理由を説明してください。
Aは0である
Bは-1である。1つ目の条件式に当てはまるから。
Cは-2である。p == NULLであるし、input_lengthが5で0よりも大きいから
Dは0である。
Eは-1である。input_lengthが15でcapacityの10よりも大きいから。


2. Eの場合、2つ目のif文の条件判定は
   実行されますか。
   理由とともに説明してください。
されない。1つ目の条件式に当てはまって-1になるから。


3. 1つ目と2つ目のif文の順番を
   入れ替えた場合、Eの戻り値は
   どうなりますか。
   理由とともに説明してください。
-2になる。プログラムの順番として上からやっていくので、条件式を前に出せば、それから実行されていく。



=======================================================================================================



【Day4：コード読解 第3問】

#include <stdint.h>
#include <stddef.h>

int checkInput(const uint8_t *p,
               size_t input_len,
               size_t capacity)
{
    if (p == NULL && input_len > 0) {
        return -1;
    }

    if (input_len >= capacity) {
        return -2;
    }

    return 0;
}

■ 呼び出し側

uint8_t data[16] = {0}; // 入力元
uint8_t rx[8] = {0};    // 受信先

checkInput(data, 7, 8);  // A
checkInput(data, 8, 8);  // B
checkInput(data, 9, 8);  // C
checkInput(NULL, 0, 8);  // D
checkInput(NULL, 8, 8);  // E

■ 本来の仕様

・入力長が0でも正常とする。
・入力長が最大容量と等しくても正常とする。
・入力長が最大容量を超えた場合はエラーとする。
・入力長が1以上でNULLの場合はエラーとする。

■ 問題

1. A～Eそれぞれの戻り値と、
   その理由を説明してください。
Aは0。
Bは-2。2つ目の条件式に当てはまる。
cは-2。2つ目の条件式に当てはまる。
Dは0。
Eは―1。1つ目の条件式に当てはまる。


2. この関数には、本来の仕様と異なる
   動作をする箇所があります。
   どこに問題があるか説明してください。
2つ目の条件式の所。capacityと同じ数は大丈夫なはずであるが。今回の条件式では、いけない設定になっている。


3. 問題のある条件式を修正し、
   修正する理由を説明してください。
if (input_len > capacity) {
        return -2;
    }
入ってくる値の数はcapacityの数と同じは大丈夫



=======================================================================================================



【Day4：コード作成 第1問】

■ 想定する状況

入力元のデータを受信先の固定長バッファに
格納する前に、入力条件を検証する。

■ 作成する関数

関数名：validateInput

■ 引数

・入力元データの先頭アドレス
・入力データの長さ
・受信先バッファの最大容量

■ 戻り値

 0：正常
-1：ポインタがNULLかつ入力長が1以上
-2：入力長が最大容量を超えている

■ 仕様

・入力長が0の場合はNULLでも正常とする。
・入力長と最大容量が等しい場合は正常とする。
・NULLの検証を容量の検証より先に行う。
・データの読み取りや転送は行わない。

■ 実装条件

・必要なヘッダーファイルを記述する。
・適切なデータ型を自分で選択する。
・関数の定義から自分で記述する。
・main関数で正常時と異常時の動作を確認する。
・コンパイルして動作を確認する。

■ 提出内容

1. 作成したコード
2. 各検証処理が必要な理由
3. 実行結果

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int validateInput(const uint8_t *p, size_t input_length, size_t capacity);

int main(void)
{
   uint8_t data[10] = {10, 20, 30, 40, 50};
   uint8_t rx[10] = {0};
   size_t input_length = 5;
   size_t capacity = sizeof(rx);

   int answer = validateInput(data, input_length, capacity);

   size_t input_length1 = 10;
   int answer1 = validateInput(data, input_length1, capacity);

   size_t input_length2 = 11;
   int answer2 = validateInput(data, input_length2, capacity);

   int answer3 = validateInput(NULL, input_length, capacity);

   size_t input_length4 = 0;
   int answer4 = validateInput(NULL, input_length4, capacity);

   printf("%d\n", answer);

   printf("%d\n", answer1);

   printf("%d\n", answer2);

   printf("%d\n", answer3);

   printf("%d\n", answer4);

}


int validateInput(const uint8_t *p, size_t input_length, size_t capacity)
{
   if (p == NULL && input_length > 0) {
      return -1;
   }

   if (input_length > capacity) {
      return -2;
   }

   return 0;
}

1. NULLの検証が必要な理由を説明する。
NULLの検証をしないと、メモリアドレスがない値に対してアクセスしようとしてしまい、その値を使おうとすると未定義動作になるためです。

2. 容量の検証が必要な理由を説明する。
容量よりも多くなると、容量外のメモリアドレスに書き込んでしまい、未定義動作になるから。

3. 異常時と境界値を確認するコードを追加する。
正常な動作をしているからと言って、関数の中身が正しいとは限らないから、確認するテストをする。



=======================================================================================================



【Day4：コード作成 第2問・応用】

■ 想定する状況

通信テスターにおいて、入力元の配列から
受信先のバッファへデータを転送する。

転送前に、入力元と受信先の両方について
安全性を検証する関数を作成する。

■ 関数名

validateTransfer

■ 引数

・入力元のポインタ
・受信先のポインタ
・転送予定のデータ量
・入力元の最大容量
・受信先の最大容量

■ 戻り値

 0：正常
-1：入力元のポインタ異常
-2：受信先のポインタ異常
-3：入力元の容量超過
-4：受信先の容量超過

■ 仕様

・転送予定のデータ量が0の場合は、
  両方のポインタがNULLでも許容する。

・転送予定のデータ量が1以上の場合は、
  両方のポインタがNULLでないこと。

・入力元の容量を超えて読み取ってはいけない。

・受信先の容量を超えて書き込んではいけない。

・転送予定のデータ量と容量が等しい場合は
  正常とする。

・複数の異常が存在する場合は、
  -1、-2、-3、-4の順番で優先する。

・実際のデータの読み取りや転送は行わない。

■ main関数の実装条件

・入力元の配列を用意する。
・受信先の配列を用意する。
・両方の配列の容量をsizeofで取得する。
・正常時、異常時、境界値のテストを行う。
・各テストの戻り値を表示する。

■ 提出内容

1. 作成したコード全体

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int validateTransfer(
   const uint8_t *input,
   const uint8_t *receive,
   size_t input_length,
   size_t input_capacity,
   size_t receive_capacity);

int main(void)
{
   uint8_t input[5] = {10, 20, 30, 40, 50};
   uint8_t receive[5] = {0};
   size_t input_length = 5;
   size_t input_capacity = sizeof(input);
   size_t receive_capacity = sizeof(receive);

   int answer = validateTransfer(input, receive, input_length, input_capacity, receive_capacity);
   printf("%d\n", answer);

}

int validateTransfer(
   const uint8_t *input,
   const uint8_t *receive,
   size_t input_length,
   size_t input_capacity,
   size_t receive_capacity)
{
   if (input == NULL && input_length >= 1) {
      return -1;
   }

   if (receive == NULL && input_length >= 1) {
      return -2;
   }

   if (input_capacity < input_length) {
      return -3;
   }

   if (receive_capacity < input_length) {
      return -4;
   }

   return 0;
}

2. 入力元の容量も検証する必要がある理由
入力元の配列の範囲外に登録してある値にアクセスすると未定義動作が起こるため

3. 受信先のポインタも検証する必要がある理由
受信先のポインタに入っているメモリアドレスがないと、入れる値のメモリ分を保存する場所が分からない上、そのまま値を書き込むと未定義動作も発生するから。

4. 複数の異常が存在する場合に、
   検証の優先順位を決める理由
関数の戻り値は1つしか返せない為、区別して戻り値の値を決めておく必要がある。



=======================================================================================================



【Day4：コード作成 第3問・発展】

■ 目的

入力元と受信先の安全性を検証し、
発生しているすべての異常を報告する。

■ 関数名

checkTransfer

■ 引数

・入力元のポインタ
・受信先のポインタ
・転送予定のデータ量
・入力元の最大容量
・受信先の最大容量

■ エラーの定義

0x00：異常なし
0x01：入力元のポインタ異常
0x02：受信先のポインタ異常
0x04：入力元の容量超過
0x08：受信先の容量超過

■ 仕様

・転送量が0の場合はNULLを許容する。

・転送量が1以上の場合はNULLを許容しない。

・入力元と受信先の容量をそれぞれ検証する。

・転送量と容量が等しい場合は正常とする。

・複数の異常が発生している場合は、
  ビットマスクで全異常を記録する。

・異常を1つ発見しても検証を終了しない。

・実際のデータの読み取りや転送は行わない。

■ 提出内容

1. ヘッダーファイルと関数のコード
#include <stdint.h>
#include <stddef.h>

uint8_t checkTransfer(
   uint8_t *input, 
   uint8_t *receive, 
   size_t input_length, 
   size_t input_capacity, 
   size_t receive_capacity)
{
   uint8_t error = 0x00;

   if (input == NULL && input_length > 0) {
      error |= 0x01;
   }

   if (receive == NULL && input_length > 0) {
      error |= 0x02;
   }

   if (input_length > input_capacity) {
      error |= 0x04;
   }

   if (input_length > receive_capacity) {
      error |= 0x08;
   }

   return error;
}

2. 戻り値のデータ型を選択した理由
uint8_tは8bitの値を返すから

3. エラーコードに0x01、0x02、0x04、
   0x08を使用する理由
それぞれのエラーの種類をbitで分けて、伝えるため。

4. 前問の関数と今回の関数の設計上の違い
戻り値で1つだけのエラーコードを返すのと。今回のように、8bitで8種類の情報に分けて、その中でエラーの種類を1回で複数情報を渡せる。