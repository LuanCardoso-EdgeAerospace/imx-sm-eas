#include "brd_sm_ddrciecc.h"
#include "sm.h"

#define BASEADDR (0x4e080000)
volatile uint32_t *ddrc = (uint32_t *) BASEADDR;
#define DDRC_MAX_OFFSET (0x125C)

volatile uint32_t regSel=0;

int32_t BRD_SM_ControlSetDDRC_sel(uint32_t ctrlId, uint32_t numVal, const uint32_t *val){
    if (val[0] > DDRC_MAX_OFFSET){
        return SM_ERR_NOT_SUPPORTED;
    }
    //todo: more robust validation is needed.
    regSel = val[0];
    return SM_ERR_SUCCESS;
}

int32_t BRD_SM_ControlGetDDRC_sel(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn){
    numRtn[0] = 1;
    rtn[0] = regSel;
    return SM_ERR_SUCCESS;
}

int32_t BRD_SM_ControlSetDDRC_acc(uint32_t ctrlId, uint32_t numVal, const uint32_t *val){
    Write32(BASEADDR+regSel, val[0]);
    return SM_ERR_SUCCESS;
}

int32_t BRD_SM_ControlGetDDRC_acc(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn){
    numRtn[0]=1;
    rtn[0]=Read32(BASEADDR+regSel);
    return SM_ERR_SUCCESS;
}



#if 0
int32_t BRD_SM_ControlSetDDRCIECC(uint32_t ctrlId, uint32_t numVal, const uint32_t *val){
    //todo: Proper bound controls
    if (ctrlId <= DDRC_MAX_OFFSET){
        ddrc[ctrlId] = val[0];
        return SM_ERR_SUCCESS;
    }
    else{
        // return SM_ERR_NOT_FOUND;
        return -77;
    }

}

int32_t BRD_SM_ControlGetDDRCIECC(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn){
    //Check if ctrlId is a valid offset from the offset list
    if (ctrlId <= DDRC_MAX_OFFSET){
        numRtn[0]=1;
        rtn[0] = ddrc[ctrlId];
        return SM_ERR_SUCCESS;
    }
    else{
        return -77;
    }

}
#endif