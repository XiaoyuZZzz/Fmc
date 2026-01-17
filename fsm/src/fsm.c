
#include "fsm.h"

/**
 * @function    : get_bfans_action_map();
 * @brief       : 获取鼓风机动作表
 * @param[in]   : uint8_t *total   - 动作表总数
 * @return      : bfans_action_map - 动作表地址
 * @note        : 无
 */
void fsm_init(pFSM_T pfsm, pACTION_MAP_T paction_map, uint8_t act_sum) {
    pfsm->act_sum     = act_sum;
    pfsm->nstate      = 0;
    pfsm->pstate      = 0;
    pfsm->paction_map = paction_map;
}

/**
 * @function    : fsm_state_transfer
 * @brief       : 状态转移请求
 * @param[in]   : pfsm     - 状态机控制结构指针
 * @param[in]   : state_id - 目标状态ID
 * @return      : uint8_t  - 0:成功 1:失败(状态不存在)
 * @note        : 验证目标状态是否存在, 存在则设置下一状态
 */
uint8_t fsm_state_transfer(pFSM_T pfsm, uint8_t state_id) {
    uint8_t i = 0;
    
    // 遍历事件表, 查找是否存在指定状态
    for (i = 0; i < pfsm->act_sum; i++) {
        // 判断是否存在状态, 
        if (state_id == pfsm->paction_map[i].state_id) {
            // 是则更新目标状态, 准备执行状态切换
            pfsm->pstate = state_id;
            
            return 0;
        }
    }
    
    return 1;
}

/**
 * @function    : action_perfrom
 * @brief       : 执行状态动作
 * @param[in]   : pfsm - 状态机控制结构指针
 * @return      : 无
 * @note        : 根据状态变化执行相应的进入、退出和运行动作
 */
void action_perfrom(pFSM_T pfsm) {
    if (pfsm->nstate != pfsm->pstate) {
        // 这里使用的nstate和pstate都是经过验证的状态ID
        if (NULL != pfsm->paction_map[pfsm->nstate].exit_action) {
            /* 执行当前状态的退出动作 */
            pfsm->paction_map[pfsm->nstate].exit_action();
        }
        
        /* 切换当前状态到下一状态 */
        pfsm->nstate = pfsm->pstate;
        
        if (NULL != pfsm->paction_map[pfsm->nstate].entry_action) {
            /* 执行新状态的进入动作 */
            pfsm->paction_map[pfsm->nstate].entry_action();
        }
        
        // 下个周期再执行新状态
        return;
    }
    
    if (NULL != pfsm->paction_map[pfsm->nstate].run_action) {
        /* 执行当前状态的运行动作 */
        pfsm->paction_map[pfsm->nstate].run_action();
    }
}
