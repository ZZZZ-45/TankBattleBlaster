// Fill out your copyright notice in the Description page of Project Settings.


#include "MapPrimaryDataAsset.h"
#include "BattleBlasterGameInstance.h"
#include "Kismet/GameplayStatics.h"

int32 UMapPrimaryDataAsset::SetMapLength(AActor* actor)
{
    UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(actor);
    if (!GameInstance)
    {
        return MapLength;
    }
    UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
    if (!BattleBlasterGameInstance)
    {
        return MapLength;
    }
    MapLength = MapLength + BattleBlasterGameInstance->CurrentVictoryNum * 2;
    return MapLength;
}

void UMapPrimaryDataAsset::SetMapArray()
{
    MapArray.SetNum(MapLength);
    //初始化地图数组的值
    while (!Outer)
    {
        for (int16 i = 0;i < MapLength;i++)
        {
            MapArray[i].SetNum(MapLength);
            for (int16 j = 0;j < MapLength;j++)
            {
                if (i == 0 || i == MapLength - 1 || j == 0 || j == MapLength - 1)
                {
                    MapArray[i][j] = '9';
                    continue;
                }
                MapArray[i][j] = '0';
            }
        }
        SetMaze();
        MapArray[MapLength - 2][MapLength - 2] = 'O';// 假设 'O' 对应逃出口
        MapArray[1][1] = '0'; // 确保起点是空的]
        OuterMaze(1, 1);
    }
    for (int16 i = 1;i < MapLength - 1;i++)
    {
        for (int16 j = 1;j < MapLength - 1;j++)
        {
            if (MapArray[i][j] == '1') MapArray[i][j] = '0';
        }
    }
    

    PutAITank();
    PutTowers();

    //确保出生点安全
    for (int16 i = 1;i < 3;i++)
    {
        for (int16 j = 1;j < 3;j++)
        {
            if (MapArray[i][j] != '9')
            {
                MapArray[i][j] = '0';
            }
        }
    }

    //便于下次循环生成地图
    Outer = false;
    //防止地图长度累积
    MapLength =StartMapLength;

}

void UMapPrimaryDataAsset::SetMaze()
{
    int M = MapWallPutPercent * (MapLength - 2) * (MapLength - 2);
    int maxAttempts = M * MapLength; // 防止死循环
    while (M > 0 && maxAttempts > 0)
    {
        maxAttempts--;
        // 随机选一个内部起点
        int i = FMath::RandRange(1, MapLength - 2);
        int j = FMath::RandRange(1, MapLength - 2);

        if (MapArray[i][j] != '0') // 假设 '0' 为空位置
            continue;

        // 确定连续长度和方向
        int len = FMath::RandRange(2, 4);
        int dir = FMath::RandRange(1, 4); // 1上, 2下, 3左, 4右

        // 放置第一个墙体
        MapArray[i][j] = '9'; // 假设 '9' 对应墙体
        M--;

        // 沿方向继续放置
        for (int k = 1; k < len; k++)
        {
            int ni = i, nj = j;
            if (dir == 1) ni = i - k;
            else if (dir == 2) ni = i + k;
            else if (dir == 3) nj = j - k;
            else if (dir == 4) nj = j + k;

            // 边界检查：只允许在 1~8 的内部区域
            if (ni < 1 || ni > MapLength - 2 || nj < 1 || nj > MapLength - 2)
                break;

            // 如果目标位置已经是墙，停止延伸
            if (MapArray[ni][nj] == '9')
                break;

            MapArray[ni][nj] = '9';
            M--;
            if (M <= 0) break;
        }
    }
}

void UMapPrimaryDataAsset::PutTowers()
{
    int M = MapTowerPutPercent * (MapLength - 2) * (MapLength - 2);
    int maxAttempts = M * MapLength; // 防止死循环
    while (M > 0 && maxAttempts > 0)
    {
        maxAttempts--;
        // 随机选一个内部起点
        int i = FMath::RandRange(1, MapLength - 2);
        int j = FMath::RandRange(1, MapLength - 2);

        if (MapArray[i][j] == '0')// 假设 '0' 为空位置i+j>4防止玩家被蹲出生点
        {
            MapArray[i][j] = '8'; // 假设 '8' 对应炮塔
            M--;
        }
        continue;
    }

}

void UMapPrimaryDataAsset::PutAITank()
{
    int M = MapAITankPutPercent * (MapLength - 2) * (MapLength - 2);
    int maxAttempts = M * MapLength; // 防止死循环
    while (M > 0 && maxAttempts > 0)
    {
        maxAttempts--;
        // 随机选一个内部起点
        int i = FMath::RandRange(1, MapLength - 2);
        int j = FMath::RandRange(1, MapLength - 2);

        if (MapArray[i][j] == '0')// 假设 '0' 为空位置,i+j>4防止玩家被蹲出生点
        {
            MapArray[i][j] = '7'; // 假设 '7' 对应AITank
            M--;
        }
        continue;
    }
}

void UMapPrimaryDataAsset::OuterMaze(int16 x, int16 y)
{
    if (MapArray[x][y] == 'O')// 假设 'O' 对应逃出口
    {
        Outer = true;
        return;
    }
    else if (MapArray[x][y] == '9' || MapArray[x][y] == '1')
    {
        return;
    }
    MapArray[x][y] = '1';
    OuterMaze(x + 1, y);
    OuterMaze(x - 1, y);
    OuterMaze(x, y + 1);
    OuterMaze(x, y - 1);
}
