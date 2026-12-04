通信テスターの状態を、uint8_t型の変数flagsで管理する。

各ビットの役割を以下のように定める。

bit 0：送信完了（TX_COMPLETE）
bit 2：受信完了（RX_COMPLETE）
bit 4：タイムアウト（TIMEOUT）
bit 6：通信エラー（ERROR）

【課題】

① 各ビットマスクを#defineを使って
   16進数で定義してください。

② flagsをuint8_t型で宣言し、
   すべてのビットをOFFで初期化してください。

③ flagsとビットマスクの役割の違いを
   自分の言葉で説明してください。

   bit 0 = 00000001
   bit 2 = 00000100
   bit 4 = 00010000
   bit 6 = 01000000

#include <stdint.h>

#define TX_COMPLETE 0x01
#define RX_COMPLETE 0x04
#define TIMEOUT 0x10
#define ERROR 0x40

uint8_t flags = 0x00;

flagsとは現在のon, offの状態。
ビットマスクは操作、確認したいビットの位置を指定する値。



=======================================================================================================




通信テスターの状態をuint8_t型の変数flagsで管理する。

各ビットの役割を以下のように定める。

bit 1：送信完了（TX_COMPLETE）
bit 3：受信完了（RX_COMPLETE）
bit 5：タイムアウト（TIMEOUT）
bit 7：通信エラー（ERROR）

【課題】

① 各ビットマスクを#defineを使って
   16進数で定義してください。

② flagsをuint8_t型で宣言し、
   すべてのビットをOFFで初期化してください。

③ flagsとビットマスクの役割の違いを
   自分の言葉で説明してください。


#include <stdint.h>

#define TX_COMPLETE 0x02
#define RX_COMPLETE 0x08
#define TIMEOUT 0x20
#define ERROR 0x80

uint8_t flags = 0x00;

flagsは現在のbitの状態の変数。今回は16進数で表している。
ビットマスクは、操作や確認をしたいビットの位置を指定する値




=======================================================================================================




通信テスターの状態をuint8_t型の変数flagsで管理する。

各ビットの役割を以下のように定める。

bit 2：送信完了（TX_COMPLETE）
bit 3：受信完了（RX_COMPLETE）
bit 5：タイムアウト（TIMEOUT）
bit 7：通信エラー（ERROR）

【課題】

① 各ビットマスクを#defineを使って
   16進数で定義してください。

② flagsをuint8_t型で宣言し、
   すべてのビットをOFFで初期化してください。

③ flagsとビットマスクの役割の違いを
   自分の言葉で説明してください。


#include <stdint.h>

#define TX_COMPLETE 0x04
#define RX_COMPLETE 0x08
#define TIMEOUT 0x20
#define ERROR 0x80

uint8_t flags = 0x00;

flagsは現状のbitの値の変数。
ビットマスクは操作や確認したいbitの位置を指定する値



=======================================================================================================




#include <stdio.h>
#include <stdint.h>

#define TX_COMPLETE 0x01
#define RX_COMPLETE 0x08
#define ERROR       0x80

int main(void)
{
    volatile uint8_t flags = 0x81; //10000001

    flags |= RX_COMPLETE; // 1 = onにするから 10001001

    flags &= ~TX_COMPLETE; // 0 = offにするから 00000001

    if ((flags & ERROR) != 0) {
        printf("ERROR\n");
    }

    return 0;
}


① flagsの初期値を2進数で表してください。
10000001

② flags |= RX_COMPLETE;
   この処理後のflagsの値を2進数と16進数で
   表し、処理の内容を説明してください。
10001001 0x89
10000001というflagsに対してRX_COMPLETE 0x08で2進数で表すと00001000で10000001と00001000で|して10001001になる。

③ flags &= ~TX_COMPLETE;
   この処理後のflagsの値を2進数と16進数で
   表し、処理の内容を説明してください。
10001000 0x88
flagsが10001001でTX_COMPLETE 0x01を2進数で表すと00000001だから、まず～をやる。TX_COMPLETEの値を反転するという事で、11111110になる。&で0にするから10001001と11111110を&するから10001000になる。

④ ERRORは表示されるか、理由とともに
   説明してください。
表示される。理由はflags & ERRORをやる事によって、ERRORの0x80 = 10000000とflagsの10001000を&する。その時にERRORの桁7bitの所が0じゃなければERRORをprintfするという事で、0じゃない = 1なのでERRORが表示される。

⑤ volatileの役割を説明してください。
   また、volatileだけで処理の競合を
   防ぐことができるか説明してください。
volatileがある事によって、コードに書かれている変数への読み書きを省略させないようにできる。
処理の競合を防ぐことはできない。競合は複数の処理が1つのデータをお互いに読み書きして順序が誤作動を起こすことであるが。volatileはあくまで、コードにある変数の読み書きを省略させないようにできる事であって処理の競合を防ぐ同期の中の排他制御にはならない。

⑥ 今回のコードにvolatileは必要か、
   理由とともに説明してください。
必要か分からない。