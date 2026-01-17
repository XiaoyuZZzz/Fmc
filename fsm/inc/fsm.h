#ifndef FSM_H__
#define FSM_H__

#include <stdint.h>
#include <stdbool.h>

#include "fsm_user.h"

#ifndef NULL
#define NULL   ((void*)(0))
#endif // !NULL

typedef void (*STATE_ACTION)(void);


typedef struct ACTION_MAP {
    uint8_t         state_id;       /* 状态id */
    STATE_ACTION    entry_action;   /* 进入动作 */
    STATE_ACTION    run_action;     /* 运行动作 */
    STATE_ACTION    exit_action;    /* 退出动作 */
} ACTION_MAP_T, *pACTION_MAP_T;

/* 状态机控制结构 */
typedef struct FSM {
    uint8_t act_sum;                /* 状态总数 */
    uint8_t nstate;                 /* 当前状态 */
    uint8_t pstate;                 /* 下个状态 */
    pACTION_MAP_T paction_map;      /* 状态动作表 */
} FSM_T, *pFSM_T;

void fsm_init(pFSM_T pfsm, pACTION_MAP_T paction_map, uint8_t act_sum);
uint8_t fsm_state_transfer(pFSM_T pfsm, uint8_t state_id);
void action_perfrom(pFSM_T pfsm);

#endif /* FSM_H__ */
