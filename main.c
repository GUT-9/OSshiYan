#include <stdio.h>
#include <stdbool.h>

#define InputJobs 4

#define INPUTCHOOSE//输入选择文件

#define SWAP(a, b)  do{ Job t = (a); (a) = (b); (b) = t; }while(0)


typedef struct {
    char name;
    int arrivalTime;
    int needTime;
    int flag; //0:未到达 1:内存中 2:到达但未进入内存 3:运行完成
} Job;

int main() {
    Job jobs[InputJobs];
    int n;
    int tick = 0; // 初始化时间片
    int overJobNum = 0; //完成的任务数


    //内存容纳作业道数
#ifdef INPUTCHOOSE
    FILE *fp = fopen("G:\\c\\untitled\\jobs.txt", "r");
    if (!fp) {
        perror("fopen");
        return 1;
    }
    fscanf(fp, "%d", &n); // 第一行
    if (n < 1 || n > 4) {
        fclose(fp);
        return 1;
    }
    for (int i = 0; i < InputJobs; ++i) {
        fscanf(fp, " %c %d %d", &jobs[i].name, &jobs[i].arrivalTime, &jobs[i].needTime);
        jobs[i].flag = 0;
    }
    fclose(fp);
#else


    scanf("%d", &n);

    // 读取作业信息
    for (int i = 0; i < InputJobs; i++) {
        scanf(" %c %d %d", &jobs[i].name, &jobs[i].arrivalTime, &jobs[i].needTime);
    }
#endif
    // 初始化内存中的作业
    // Job RAM[n];

    // 排序
    if (jobs[0].arrivalTime > jobs[1].arrivalTime)
        SWAP(jobs[0], jobs[1]);
    if (jobs[2].arrivalTime > jobs[3].arrivalTime)
        SWAP(jobs[2], jobs[3]);
    if (jobs[0].arrivalTime > jobs[2].arrivalTime)
        SWAP(jobs[0], jobs[2]);
    if (jobs[1].arrivalTime > jobs[3].arrivalTime)
        SWAP(jobs[1], jobs[3]);
    if (jobs[1].arrivalTime > jobs[2].arrivalTime)
        SWAP(jobs[1], jobs[2]);


    int RAM_count = 0;

    // 模拟作业调度
    while (true) {
        // printf("Tick: %d\n", tick);
        for (int i = 0; i < InputJobs; i++) {
            // printf("Job %c arrived at %d tick\n", jobs[i].name, jobs[i].needTime);
        }


#if 1  //先来先服务调度
        // 检查是否有新作业到达
        for (int i = 0; i < InputJobs; i++) {
            if (((jobs[i].arrivalTime == tick) && (jobs[i].flag == 0)) || (
                    (jobs[i].arrivalTime < tick) && (jobs[i].flag == 2))) {
                // 检查内存是否已满
                if (RAM_count < n) {
                    //总共就四个任务，当有等待的出现又有空闲位置，一定是还剩最后两个或者最后一个
                    if (jobs[i].flag == 2 && i == 2) {
                        if (jobs[2].needTime <= jobs[3].needTime) {
                            jobs[2].flag = 1;
                            RAM_count++;
                        } else {
                            jobs[3].flag = 1;
                            RAM_count++;
                        }
                    } else {
                        //其他情况按顺序加入内存就行
                        jobs[i].flag = 1;
                        RAM_count++;
                    }
                } else {
                    jobs[i].flag = 2;
                    // printf("Memory is full, cannot load job %c\n", jobs[i].name);
                }
            }
        }
#endif


        for (int i = 0; i < InputJobs; i++) {
            if (jobs[i].flag == 1) {
                int i1 = i;
                i++;
                for (; i < InputJobs; i++) {
                    if (jobs[i].flag == 1) {
                        //i是内存中第二个任务，i1是第一个
                        if (jobs[i1].needTime <= jobs[i].needTime) {
                            //如果先来的任务时间小于或等于后面的任务的剩余需要时间，就就执行先来的，需要时间--
                            jobs[i1].needTime--;
                            i = i1;
                            break;
                        } else {
                            jobs[i].needTime--;
                            break;
                        }
                    }
                    if (i == InputJobs - 1) {
                        i = i1;
                        jobs[i].needTime--;
                        break;
                    }
                }

                if (jobs[i].needTime == 0) //移除 在内存中未移除的 完成作业
                {
                    jobs[i].flag = 3;
                    RAM_count--;
                    overJobNum++;
                    printf("%c \t", jobs[i].name);
                }
                break; //只执行一次，一次只跑内存中的一个程序
            }
        }


        // 如果所有作业都完成，结束模拟
        if (overJobNum >= InputJobs) {
            break;
        }

        tick++;
    }

    return 0;
}
