/**
 * ============================================================
 *  文件：万顺然.c
 *  组别：黄金矿工（全国大学生智能汽车竞赛）
 *  说明：软件起步模板。数据流与函数骨架已搭好，
 *        每个 TODO 处按赛题补全实现即可。
 *
 *  在电脑上编译自测（Windows / Linux 均可）：
 *      gcc -std=c11 -Wall -Wextra -O2 万顺然.c -o 万顺然
 *      ./万顺然
 *
 *  数据流：
 *      传感器采集 -> 滤波 -> 状态估计 -> 决策 -> 控制 -> 执行 -> 上报
 * ============================================================
 */

#include <stdint.h>
#include <stdio.h>

/* ---------------- 1. 可调参数 ---------------- */

#define CTRL_PERIOD_MS       5    /* 控制周期 5 ms，即 200 Hz */
#define TELEMETRY_PERIOD_MS  50   /* 遥测上报周期 50 ms */
#define ADC_CHANNELS         8    /* 灰度/电磁通道数，按实际板子改 */

/* ---------------- 2. 数据结构 ---------------- */

/* 车上状态机：上电后按这个顺序走 */
typedef enum {
    CAR_IDLE = 0,   /* 上电待机 */
    CAR_SELF_TEST,  /* 自检 */
    CAR_RUN,        /* 正常行驶 */
    CAR_STOP,       /* 到点停车 */
    CAR_FAULT       /* 故障保护 */
} CarState;

/* 一帧传感器数据 */
typedef struct {
    float gyro_z;            /* 陀螺仪 Z 轴角速度，单位：度/秒 */
    float acc_x;             /* 加速度计 X 轴，单位：g */
    float acc_y;             /* 加速度计 Y 轴，单位：g */
    uint16_t adc[ADC_CHANNELS]; /* 灰度或电磁 ADC 原始值 */
} SensorFrame;

/* PID 控制器 */
typedef struct {
    float kp;
    float ki;
    float kd;
    float integ;     /* 积分累计 */
    float prev_err;  /* 上一次误差，微分用 */
    float out_min;   /* 输出下限 */
    float out_max;   /* 输出上限 */
} Pid;

/* 执行机构指令 */
typedef struct {
    float steer;     /* 转向量，-1.0 ~ +1.0 */
    float throttle;  /* 油门量，0.0 ~ 1.0 */
} ActuatorCmd;

/* ---------------- 3. 函数骨架（待实现） ---------------- */

/* 板级初始化：时钟、GPIO、串口、定时器、摄像头接口 */
static void board_init(void)
{
    /* TODO: 按主控型号补全初始化代码 */
}

/* 读一帧传感器数据，成功返回 0 */
static int sensor_read(SensorFrame *f)
{
    /* TODO: 读 IMU、读 ADC、取摄像头一行 */
    (void)f;
    return 0;
}

/* 滤波：去掉尖峰、低通、零漂校正 */
static void sensor_filter(SensorFrame *f)
{
    /* TODO: 一阶低通 y = a*x + (1-a)*y，或中值滤波 */
    (void)f;
}

/* 状态估计：由传感器推算车姿态、位置或偏差 */
static void state_estimate(const SensorFrame *f, float *error)
{
    /* TODO: 这里输出一个"偏差"，供决策使用 */
    (void)f;
    *error = 0.0f;
}

/* PID 单步计算，输入目标值与实际值，返回控制量 */
static float pid_step(Pid *p, float target, float actual)
{
    /* TODO: 位置式或增量式 PID，注意积分限幅与输出限幅 */
    (void)p;
    (void)target;
    (void)actual;
    return 0.0f;
}

/* 决策：状态机 + 控制量计算 */
static void decide(const SensorFrame *f, CarState *state, Pid *pid,
                   ActuatorCmd *cmd)
{
    float error = 0.0f;

    /* TODO: 1) 调 state_estimate 拿偏差
     *       2) 按状态机决定走、停、保护
     *       3) 用 pid_step 算转向量
     */
    (void)f;

    state_estimate(f, &error);
    (void)error;

    cmd->steer = 0.0f;
    cmd->throttle = 0.0f;
    *state = CAR_RUN;
}

/* 执行：把指令写到电机、舵机 */
static void actuator_apply(const ActuatorCmd *cmd)
{
    /* TODO: PWM 占空比换算、死区补偿、限幅 */
    (void)cmd;
}

/* 上报：串口打印一行，方便调参和录数据 */
static void telemetry_report(int tick, CarState state,
                             const SensorFrame *f, const ActuatorCmd *cmd)
{
    if (tick % (TELEMETRY_PERIOD_MS / CTRL_PERIOD_MS) != 0) {
        return; /* 没到上报周期就跳过 */
    }

    /* TODO: 改成 printf("%f,%f,...", ...) 的 CSV 行，便于 Excel 画图 */
    printf("tick=%d state=%d gyro=%.2f steer=%.2f thr=%.2f\n",
           tick, (int)state, (double)f->gyro_z,
           (double)cmd->steer, (double)cmd->throttle);
}

/* PID 初始化 */
static void pid_init(Pid *p, float kp, float ki, float kd,
                     float out_min, float out_max)
{
    p->kp = kp;
    p->ki = ki;
    p->kd = kd;
    p->integ = 0.0f;
    p->prev_err = 0.0f;
    p->out_min = out_min;
    p->out_max = out_max;
}

static const char *state_name(CarState s)
{
    switch (s) {
    case CAR_IDLE:      return "IDLE";
    case CAR_SELF_TEST: return "SELF_TEST";
    case CAR_RUN:       return "RUN";
    case CAR_STOP:      return "STOP";
    case CAR_FAULT:     return "FAULT";
    default:            return "UNKNOWN";
    }
}

/* ---------------- 4. 主函数 ---------------- */

int main(void)
{
    SensorFrame frame;
    ActuatorCmd cmd;
    Pid steer_pid;
    CarState state = CAR_IDLE;
    int i;

    board_init();
    pid_init(&steer_pid, 1.0f, 0.0f, 0.0f, -1.0f, 1.0f);

    state = CAR_SELF_TEST;
    for (i = 0; i < 3; i++) {
        sensor_read(&frame);
        sensor_filter(&frame);
        decide(&frame, &state, &steer_pid, &cmd);
        actuator_apply(&cmd);
        telemetry_report(i, state, &frame, &cmd);
    }

    printf("[OK] 模板已跑通 3 个周期，当前状态：%s\n", state_name(state));
    printf("[NEXT] 按代码里的 TODO 补全实现，再重新编译。\n");
    return 0;
}
