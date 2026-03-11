#ifndef BRD_SM_DDRCIECC_H
#define BRD_SM_DDRCIECC_H

#include "sm.h"
#include "dev_sm.h"

int32_t BRD_SM_ControlSetDDRC_sel(uint32_t ctrlId, uint32_t numVal, const uint32_t *val);
int32_t BRD_SM_ControlGetDDRC_sel(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn);

int32_t BRD_SM_ControlSetDDRC_acc(uint32_t ctrlId, uint32_t numVal, const uint32_t *val);
int32_t BRD_SM_ControlGetDDRC_acc(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn);

#endif