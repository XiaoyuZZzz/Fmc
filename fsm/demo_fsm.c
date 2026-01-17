
#include "fsm.h"
#include "demo_task.h"

/******************************************************************************/
/******************************************************************************/
/*                             define & init part                             */
/******************************************************************************/
// 状态动作表
static ACTION_MAP_T mode_action_map[] =  {
    /* state          entry action     do action     exit action */
    {MODE_IDLE,     idle_mode_entry,    idle_mode_do,    idle_mode_exit},
    {MODE_AUTO,     auto_mode_entry,    auto_mode_do,    auto_mode_exit},
    {MODE_ECO,      eco_mode_entry,     eco_mode_do,     eco_mode_exit}
};

/********************************* param part *********************************/
// 状态机
static FSM_T fsm_mode;
static uint8_t source = 0;

/******************************** printf  part ********************************/
/**
 * @function    : printf_fsm_mode();
 * @brief       : 模式状态机数据打印
 * @param[in]   : 无
 * @return      : 无
 * @note        : 用于分析模式状态情况
 */
void printf_fsm_mode(void) {
    DEBUG_LOG("mode parameter:");
    DEBUG_LOG("fsm mode : %d", fsm_mode.nstate);
    DEBUG_LOG("source   : %d", source);
}

/******************************************************************************/
/*                                 basic part                                 */
/******************************************************************************/
/** 
 * 概要:
 * 底层(basic)部分目前仅由: 模块读取构成
 * 
 * 模块读取: 主要为方便工程中其他子模块读取执行器模块相应的参数信息。
 *   
 */
/********************************* read  part *********************************/
/**
 * @function    : read_nmode();
 * @brief       : 读取当前模式
 * @param[in]   : 无
 * @return      : fsm_mode.nstate: 当前模式
 * @note        : 无
 */
uint8_t read_nmode(void) {
    return fsm_mode.nstate;
}

/**
 * @function    : read_mode_source();
 * @brief       : 读取模式来源
 * @param[in]   : 无
 * @return      : source: 模式来源
 * @note        : 0 - 系统; 1 - 4G; 2 - 按键; 3 - 蓝牙;
 */
uint8_t read_mode_source(void) {
    return source;
}

/******************************************************************************/
/*                                  HMI part                                  */
/******************************************************************************/
/** 
 * 概要:
 * 人机交互(HMI)部分目前仅由: 需求构成
 * 
 * 需求: 系统正常运行时使用, 将根据用户需求对系统模式进行修改。
 */
/******************************** demands part ********************************/
/**
 * @function    : recv_new_mode();
 * @brief       : 写入空调系统运行模式(接收外部写入)
 * @param[in]   : uint8_t* buff: 运行模式字符串
 * @return      : 无
 * @note        : 字符串第一位为运行模式，第二位为模式来源。
 */
uint8_t recv_new_mode(uint8_t* buff, uint8_t len) {
    uint8_t new_mode = 0;
    uint8_t new_source = 0;
    uint8_t result = 0;
    
    // 判定是否在参数范围内
    if (len < 2) {
        return 1;
    }
    
    // 解析模式信息
    new_mode = buff[0];
    // 解析设置来源
    new_source = buff[1];
    
    result = is_allowed_mode_set(new_mode);
    if (0 != result) {
        return result;
    }
    
    // 更新模式
    fsm_state_transfer(&fsm_mode, new_mode);
    source = new_source;
    
    return SET_RIGHT;
}

/**
 * @function    : set_air_mode();
 * @brief       : 设置空调模式
 * @param[in]   : mode - 新模式
 * @return      : 无
 * @note        : 该函数仅在系统内部调用使用
 */
void set_air_mode(uint8_t mode) {
    // 更新模式
    fsm_state_transfer(&fsm_mode, mode);
    
    source = OPERATION_FROM_SYSTEM;
}

/******************************************************************************/
/*                                  fsm part                                  */
/******************************************************************************/
/**
 * @function    : fsm_mode_init();
 * @brief       : 模式状态机初始化
 * @param[in]   : 无
 * @return      : 无
 * @note        : 需要在系统初始化时调用
 */
void fsm_mode_init(void) {
    uint8_t act_num = 0;
    
    act_num = sizeof(mode_action_map) / sizeof(ACTION_MAP_T);
    fsm_init(&fsm_mode, mode_action_map, act_num);
    
    source = 0;
}

/******************************** thread  part ********************************/
void fsm_mode_thread(void) {
    // 状态切换或保持
    action_perfrom(&fsm_mode);
}
