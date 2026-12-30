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
remaining =
result1 =
実行後のbuffer.length =

2. 2回目のappendDataの実行結果
remaining =
result2 =
実行後のbuffer.length =

3. 3回目のappendDataの実行結果
remaining =
result3 =
実行後のbuffer.length =

4. 最終的な配列の全8要素の値
data[0] =
data[1] =
data[2] =
data[3] =
data[4] =
data[5] =
data[6] =
data[7] =

5. 最終的な残容量

6. 2回目の処理で容量超過が発生しても、
   既存データが変更されない理由

7. appendDataの最初のif文が必要な理由
   （size_tの性質を踏まえて説明する）
*/