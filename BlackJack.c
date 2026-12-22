// ========================================
// 【仕様（v1.0 最短完成版）】
// ・カード：1〜13（無限デッキ方式：毎回1〜13をランダム抽選／スプリット・ダブルなし）
// ・点数計算：2〜10は数字通り、11〜13（J,Q,K）は10点
// ・A（1）の扱い：基本は11点、合計が21を超える場合のみ1点として計算
// ・ブラックジャック成立：最初の2枚で合計21（A＋10点札）なら即勝利（配当1.5倍）
// ・CPU（ディーラー）：合計値が17以上になるまでドローし続ける／アップカード：あり
// ・掛け金：あり（初期所持金：100、ベット幅：10, 30, 50 ／ 勝利+1倍、負け-1倍、引き分け±0）
// ・入力チェック：最小限（まずは正常系を通して完成優先）
// ・拡張機能：なし（山札の枚数管理・履歴保存は後回し）
//
// 【学習テクニック・縛り】
// ・ループ文 / 配列（手札管理） / 関数分割（main関数は20行以内）
// ========================================

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define CARDS 13
#define HAND 5

int randomnumber(){
    int randomnumber = (rand() % (CARDS)) + 1;
    return randomnumber;
}

void openstatus(int mymoney){
    printf("所持金：$%d\n", mymoney);
}


int betcommand;
void selectmybetcommand(){
    int selectflag = 0;
    int betnumber;
    while(selectflag == 0){
        printf("掛け金を選択して下さい（【1】$10【2】$30【3】$50）->");
        scanf("%d", &betnumber);
        if(betnumber < 1 || betnumber > 3){
            printf("※エラー：掛け金は1~3の数字から一つ選択して下さい。");
            continue;
        } else{
            if(betnumber == 1){
                betcommand = 10;
            } else if(betnumber == 2){
                betcommand = 30;
            } else{
                betcommand = 50;
            }
            selectflag = 1;
        }
    }
}

int dealerhand[HAND];
int playerhand[HAND];
void standby(){
    for(int i = 0; i < 2; i++){
        int dealercard = randomnumber();
        int playercard = randomnumber();
        dealerhand[i] = dealercard;
        playerhand[i] = playercard;
    }
    printf("相手の手札：%d, ?\n", dealerhand[0]);
    printf("自分の手札：%d, %d\n", playerhand[0], playerhand[1]);
}

int command(){
    int command;
    while(1){
        printf("次のアクションを選択してください（【1】スタンド【2】ヒット）->");
        scanf("%d", &command);
        if(command != 1 && command != 2){
            printf("※エラー：アクションは1~2のいずれかを選択してください。\n");
            continue;                
        } else{
            break;
        }
    }
    return command;
}

int calc_A(int hand[], int size, int playersum){
    int tempsum = playersum;
    int ace_count = 0;
    for(int i = 0; i < size; i++){
       if(hand[i] == 1){
            ace_count++;
       }
    }
    while(tempsum > 21 && ace_count > 0){
        tempsum -= 10;
        ace_count--;
    }
    return tempsum;
}

int playersum = 0;
int judgeflag = 0;
void mynextaction(int commandnumber){
    if(commandnumber == 1 || commandnumber == 2){
        if(commandnumber == 2){
            for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++){
                if(playerhand[i] == 0){
                    playerhand[i] = randomnumber();
                    break;
                }
            }
        } else if(commandnumber == 1){
            judgeflag++;
        }
        int tempsum = 0;
        int tempplayerhand = 0;
        for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++ ){
            tempplayerhand = playerhand[i];
            if(tempplayerhand > 10 && tempplayerhand < 14){
                tempplayerhand = 10;
            }
            if(tempplayerhand == 1){
                tempplayerhand = 11;
            }
            tempsum += tempplayerhand;
        }
        playersum = tempsum;
        if(playersum > 21){
            playersum = calc_A(playerhand, HAND, playersum);
        }
        printf("自分の手札：【合計】%d ", playersum);
        for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++){
            printf("(%d)", playerhand[i]);
        }
        printf("\n");
        if(playersum > 21){
            judgeflag++;
        }
    }
}

int dealersum = 0;
void dealernextaction(){
    int tempsum = 0;
    int tempdealerhand = 0;
    for(int i = 0; i < sizeof(dealerhand) / sizeof(dealerhand[0]); i++){
        tempdealerhand = dealerhand[i];
        if(tempdealerhand > 10 && tempdealerhand < 14){
            tempdealerhand = 10;
        }
        if(tempdealerhand == 1){
            tempdealerhand = 11;
        }
        tempsum += tempdealerhand;
    }
    if(tempsum > 21){
        tempsum = calc_A(dealerhand, HAND, tempsum);
    }
    while(tempsum < 17){
        for(int i = 0; i < sizeof(dealerhand) / sizeof(dealerhand[0]); i++){
            if(dealerhand[i] == 0){
                dealerhand[i] = randomnumber();
                tempdealerhand = dealerhand[i];
                if(tempdealerhand > 10 && tempdealerhand < 14){
                    tempdealerhand = 10;
                }
                if(tempdealerhand == 1){
                    tempdealerhand = 11;
                }
                tempsum += tempdealerhand;
                if(tempsum > 21){
                    tempsum = calc_A(dealerhand, HAND, tempsum);
                }
                break;
            }
            if(tempsum >= 17){
                break;
            }
        }
    }
    if(tempsum >= 18){
        judgeflag++;
    }
    dealersum = tempsum;
}

int upflag = 0;
int downflag = 0;
void judgement(){
    if(judgeflag >= 2){
        if(playersum < 22 && (playersum > dealersum || dealersum > 21)){
            printf("YOU WIN!\n");
            printf("自分の手札：【合計】%d ", playersum);
            for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++){
                printf("(%d)", playerhand[i]);
            }
            printf("\n");
            printf("相手の手札：【合計】%d ", dealersum);
            for(int i = 0; i < sizeof(dealerhand) / sizeof(dealerhand[0]); i++){
                printf("(%d)", dealerhand[i]);
            }
            printf("\n");
            upflag = 1;            
        } else if(playersum < dealersum || playersum > 21){
            printf("YOU LOSE...");
            if(playersum > 21){
                printf("（※バーストしました）\n");
            } else{
                printf("\n");
            }
            printf("自分の手札：【合計】%d ", playersum);
            for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++){
                printf("(%d)", playerhand[i]);
            }
            printf("\n");
            printf("相手の手札：【合計】%d ", dealersum);
            for(int i = 0; i < sizeof(dealerhand) / sizeof(dealerhand[0]); i++){
                printf("(%d)", dealerhand[i]);
            }
            printf("\n");
            downflag = 1;   
        } else{
            printf("DRAW\n");
            printf("自分の手札：【合計】%d ", playersum);
            for(int i = 0; i < sizeof(playerhand) / sizeof(playerhand[0]); i++){
                printf("(%d),", playerhand[i]);
            }
            printf("\n");
            printf("相手の手札：【合計】%d ", dealersum);
            for(int i = 0; i < sizeof(dealerhand) / sizeof(dealerhand[0]); i++){
                printf("(%d)", dealerhand[i]);
            }               
            printf("\n");
        }
    }
}

int calcmytip(int mymoney){
    if(upflag == 1){
        return mymoney + (betcommand * 2);
    } else if(downflag == 1){
        return mymoney - (betcommand);
    } else{
        return mymoney;
    }
}

int main(void){
    srand((unsigned int)time(NULL));

    int mymoney = 100;
    int initialmymoney = mymoney;
    while(mymoney > 0){
        printf("=====ブラックジャック=====\n");
        openstatus(mymoney);
        selectmybetcommand();
        standby();

        while(judgeflag < 2){
            int commandnumber = command();
            mynextaction(commandnumber);
            dealernextaction();
        }

        judgement();
        mymoney = calcmytip(mymoney);
        
        int continueflag = 0;
        printf("ゲームを続けますか？【1】YES【2】NO）->");
        scanf("%d", &continueflag);
        if(continueflag == 2){
            break;
        } else if(continueflag == 1){
            judgeflag = 0;
            playersum = 0;
            dealersum = 0;
        }
    }
    printf("残金：%d\n", mymoney);
    printf("収支：%+d\n", mymoney - initialmymoney);
}