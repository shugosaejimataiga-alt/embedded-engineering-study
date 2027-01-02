/* Phase1-Day5：コード読解 第1問 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define BUFFER_CAPACITY 8

typedef struct {
    uint8_t data[BUFFER_CAPACITY];
    size_t length;
} ByteBuffer;

int main(void)
{
    ByteBuffer buffer = {0};

    uint8_t receive1[] = {0x12, 0x00, 0x34};
    uint8_t receive2[] = {0x56, 0x78};

    memcpy(buffer.data + buffer.length,
           receive1, sizeof(receive1));

    buffer.length += sizeof(receive1);

    memcpy(buffer.data + buffer.length,
           receive2, sizeof(receive2));

    buffer.length += sizeof(receive2);

    return 0;
}

/*
【回答項目】

1. 1回目のコピー開始位置（配列の添字）
配列の0番から

2. 1回目の追記後の有効データ長
3バイト

3. 2回目のコピー開始位置（配列の添字）
配列の3番から

4. 2回目の追記後の有効データ長
5バイト

5. 最終的な配列の全8要素の値
0x12, 0x00, 0x34, 0x56, 0x78, 0x00, 0x00, 0x00

6. 最終的な残容量
3バイト

7. 途中の0x00も有効データとして保存される理由
配列に対して、値を入れる初期位置のメモリアドレスから、sizeofで調べて、そのデータが何個入るかを調べて入れるから有効データとして保存される理由。

※今回はコピーと追記の仕組みを確認するため、
  安全性の検証処理を省略しています。
*/




======================================================================================================




#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define BUFFER_CAPACITY 8

typedef struct {
    uint8_t data[BUFFER_CAPACITY];
    size_t length;
} ByteBuffer;

int appendData(ByteBuffer *buffer,
               const uint8_t *receive,
               size_t receive_length)
{
    if (buffer->length > BUFFER_CAPACITY) {
        return -1;
    }

    size_t remaining = BUFFER_CAPACITY - buffer->length;

    if (receive_length > remaining) {
        return -1;
    }

    memcpy(buffer->data + buffer->length,
           receive, receive_length);

    buffer->length += receive_length;

    return 0;
}

int main(void)
{
    ByteBuffer buffer = {0};

    uint8_t receive1[] = {0x11, 0x22, 0x33};
    uint8_t receive2[] = {0x44, 0x55, 0x66,
                          0x77, 0x88, 0x99};
    uint8_t receive3[] = {0xAA, 0xBB};

    int result1 = appendData(&buffer, receive1,
                             sizeof(receive1));

    int result2 = appendData(&buffer, receive2,
                             sizeof(receive2));

    int result3 = appendData(&buffer, receive3,
                             sizeof(receive3));

    return 0;
}

/*
【回答項目】

1. 1回目のappendDataの実行結果
remaining = 8
result1 = 0
実行後のbuffer.length = 3

2. 2回目のappendDataの実行結果
remaining = 5
result2 = -1
実行後のbuffer.length = 3

3. 3回目のappendDataの実行結果
remaining = 5
result3 = 0
実行後のbuffer.length = 5

4. 最終的な配列の全8要素の値
data[0] = 0x11
data[1] = 0x22
data[2] = 0x33
data[3] = 0xAA
data[4] = 0xBB
data[5] = 0x00
data[6] = 0x00
data[7] = 0x00

5. 最終的な残容量
3

6. 2回目の処理で容量超過が発生しても、
   既存データが変更されない理由
容量超過が起きた時は今回のコードではreturn -1で終了し、後にあるmemcpyで追加するというのは行わない為、変更されない。

7. appendDataの最初のif文が必要な理由
   （size_tの性質を踏まえて説明する）
size_tは符号なしの整数型ですが。負の数として計算結果が出た時に、符号なしの方であると、符号なし整数型に変換されて、本来の意味を誤認してしまうから、計算をする前にif文で検査、確認する必要がある。
*/



=======================================================================================================




#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define BUFFER_CAPACITY 8

typedef struct {
    uint8_t data[BUFFER_CAPACITY];
    size_t length;
} ByteBuffer;

int appendData(ByteBuffer *buffer,
               const uint8_t *receive,
               size_t receive_length)
{
    if (buffer == NULL) {
        return -1;
    }

    if (buffer->length > BUFFER_CAPACITY) {
        return -1;
    }

    if (receive_length == 0) {
        return 0;
    }

    if (receive == NULL) {
        return -1;
    }

    size_t remaining = BUFFER_CAPACITY - buffer->length;

    if (receive_length > remaining) {
        return -1;
    }

    memcpy(buffer->data + buffer->length,
           receive, receive_length);

    buffer->length += receive_length;

    return 0;
}

int main(void)
{
    ByteBuffer buffer = {0};

    uint8_t receive1[] = {0x11, 0x22, 0x33};
    uint8_t receive2[] = {0x44, 0x55, 0x66,
                          0x77, 0x88};
    uint8_t receive3[] = {0x99};

    int result1 = appendData(&buffer, receive1,
                             sizeof(receive1));

    int result2 = appendData(&buffer, NULL, 0);

    int result3 = appendData(&buffer, NULL, 2);

    int result4 = appendData(&buffer, receive2,
                             sizeof(receive2));

    int result5 = appendData(&buffer, receive3,
                             sizeof(receive3));

    return 0;
}

/*
【回答項目】

1. 1回目のappendDataの実行結果
result1 = 0
実行後のbuffer.length = 3

2. 2回目のappendDataの実行結果
result2 = 0
実行後のbuffer.length = 3

3. 3回目のappendDataの実行結果
result3 = -1
実行後のbuffer.length = 3

4. 4回目のappendDataの実行結果
result4 = 0
実行後のbuffer.length = 8

5. 5回目のappendDataの実行結果
result5 = -1
実行後のbuffer.length = 8

6. 最終的な配列の全8要素の値
data[0] = 0x11
data[1] = 0x22
data[2] = 0x33
data[3] = 0x44
data[4] = 0x55
data[5] = 0x66
data[6] = 0x77
data[7] = 0x88

7. 最終的な残容量
0

8. 2回目と3回目は、どちらもreceiveに
   NULLを渡している。
   それぞれの戻り値になる理由を説明する。
2回目はreceive_lengthで0の条件式に引っ掛かっているので。
3回目はreceiveのポインタのNULLという所の条件式に引っ掛かっているので。

9. receive_length == 0 の検証を
   receive == NULL の検証より先に
   行っている理由を説明する。
receive == NULLの条件式を先にしてしまうと、receive_length == 0の条件式にも当てはまっていながらも、同じエラーの-1と出てしまうから。

10. 容量検証の条件式を
    receive_length > remaining
    ではなく
    receive_length >= remaining
    に変更すると、どのような問題が
    発生するか説明する。
容量を超えた時だけエラーを出すのが出来なくなってしまうから。

*/



=======================================================================================================




【構造体】
型名：ByteBuffer
・data：uint8_t型の配列（最大容量8バイト）
・length：size_t型の有効データ長

【関数】
関数名：appendData

引数：
・ByteBuffer *buffer
・const uint8_t *receive
・size_t receive_length

戻り値：
・正常終了：0
・異常終了：-1

【処理仕様】

1. bufferがNULLの場合はエラーとする。

2. 現在の有効データ長が最大容量を
   超えている場合はエラーとする。

3. 新規受信データ長が0の場合は、
   何も変更せず正常終了する。

4. 新規受信データ長が0より大きく、
   receiveがNULLの場合はエラーとする。

5. 残容量を計算する。

6. 新規受信データが残容量を超える場合は
   エラーとする。

7. 既存データの直後に新規データを追記する。

8. 有効データ長を更新する。

9. 正常終了する。

【制約】
・エラー時は既存データと有効データ長を
  変更しないこと。
・容量ちょうどの追記を許可すること。
・memcpyを使用すること。
・コピー元とコピー先は重複しない前提とする。

【作成範囲】
・必要なヘッダーファイルのインクルード
・最大容量の定義
・構造体の定義
・appendData関数の実装


#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define data_capacity 8

typedef struct {
  uint8_t data[data_capacity];
  size_t buffer_length;
} byteBuffer;

int appendData(
  byteBuffer *buffer,
  const uint8_t *receive,
  size_t receive_length
)
{
  if (buffer == NULL) {
    return -1;
  }

  if (buffer->buffer_length > data_capacity) {
    return -1;
  }

  if (receive_length == 0) {
    return 0;
  }

  size_t remaining = data_capacity - buffer->buffer_length;

  if (receive == NULL) {
    return -1;
  }

  if (receive_length > remaining) {
    return -1;
  }

  memcpy (
    buffer->data + buffer->buffer_length,
    receive, receive_length);

  buffer->buffer_length += receive_length;

  return 0;
}




=======================================================================================================




【構造体】

型名：ByteBuffer

・data
  uint8_t型の配列（最大容量16バイト）

・length
  size_t型の有効データ長


【関数】

関数名：appendData

引数：
・ByteBuffer *buffer
・const uint8_t *receive
・size_t receive_length

戻り値の型：int


【戻り値の仕様】

 0：正常終了
-1：bufferがNULL
-2：有効データ長が最大容量を超えている
-3：receiveがNULL（受信データ長が0より大きい場合）
-4：新規受信データが残容量を超えている


【処理仕様】

1. bufferがNULLでないか検証する。

2. 現在の有効データ長が正常か検証する。

3. 新規受信データ長が0の場合は、
   何も変更せず正常終了する。

4. receiveがNULLでないか検証する。

5. 残容量を計算する。

6. 新規受信データが残容量に収まるか検証する。

7. 既存データの直後に新規データを追記する。

8. 有効データ長を更新する。

9. 正常終了する。


【制約】

・memcpyを使用すること。
・容量ちょうどの追記を許可すること。
・エラー時は既存データと有効データ長を
  変更しないこと。
・コピー元とコピー先は重複しない前提とする。


【作成範囲】

・必要なヘッダーファイル
・最大容量の定義
・構造体の定義
・appendData関数の実装

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define BUUFER_CAPACITY 16

typedef struct {
  uint8_t data[BUFFER_CAPACITY];
  size_t length;
} ByteBuffer;


int appendData(
  ByteBuffer *buffer,
  const uint8_t *receive,
  size_t receive_length
)
{
  if (buffer == NULL) {
    return -1;
  }

  if (buffer->length > BUUFER_CAPACITY) {
    return -1;
  }

  if (receive_length == 0) {
    return 0;
  }

  if (receive == NULL) {
    return -1;
  }

  size_t remaining = BUFFER_CAPACITY - buffer_length;

  if (receive_length > remaining) {
    return -1;
  }

  memcpy(
    buffer->data + buffer->length,
    receive,
    receive_length
  )

  buffer_length += receive_length;

  return 0;
}