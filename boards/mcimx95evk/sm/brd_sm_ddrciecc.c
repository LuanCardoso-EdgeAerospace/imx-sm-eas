#include "brd_sm_ddrciecc.h"

#include "rpc_smt.h" /*for SMT_BUFFER_PAYLOAD*/
#include "sm.h"

#define BASEADDR (0x4e080000)
volatile uint32_t *ddrc = (uint32_t *)BASEADDR;
#define DDRC_MAX_OFFSET (0x125C)
volatile uint32_t regSel = 0;

int32_t BRD_SM_ControlSetDDRC(uint32_t ctrlId, uint32_t numVal, const uint32_t *val)
{
    const struct ddrcOp *op = (const struct ddrcOp *)val;
    if (op->regOffset > DDRC_MAX_OFFSET)
    {
        return SM_ERR_INVALID_PARAMETERS;
    }

    if (op->op == select)
    {
        regSel = op->regOffset;
    }
    else if (op->op == set)
    {
        Write32(BASEADDR + op->regOffset, op->value);
    }
    else
    {
        return SM_ERR_INVALID_PARAMETERS;
    }

    return SM_ERR_SUCCESS;
}

int32_t BRD_SM_ControlGetDDRC(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn)
{
    struct ddrcOp *op = (struct ddrcOp *)rtn;
    *numRtn = sizeof(struct ddrcOp) / sizeof(uint32_t);
    op->regOffset = regSel;
    op->value = Read32(BASEADDR + regSel);
    return SM_ERR_SUCCESS;
}

#define ERR_EN_OFF (0x1000)
#define DATA_ERR_INJECT_HI_OFF (0x1100)
#define DATA_ERR_INJECT_LO_OFF (0x1104)
#define ERR_INJECT_OFF (0x1108)
#define ADDR_ERR_INJ_OFF (0x110C)
#define EXT_ADDR_ERR_INJ_OFF (0x1110)
#define CAPTURE_EXT_DATA_HI_OFF (0x1118)
#define CAPTURE_EXT_DATA_LO_OFF (0x111C)
#define CAPTURE_DATA_HI_OFF (0x1120)
#define CAPTURE_DATA_LO_OFF (0x1124)
#define CAPTURE_ECC_OFF (0x1128)
#define ERR_DETECT_OFF (0x1140)
#define ERR_DISABLE_OFF (0x1144)
#define ERR_INT_EN_OFF (0x1148)
#define CAPTURE_ATTRIBUTES_OFF (0x114C)
#define CAPTURE_ADDRESS_OFF (0x1150)
#define CAPTURE_EXT_ADDRESS_OFF (0x1154)
#define ERR_SBE_OFF (0x1158)

// Validations are done on the client side,
int32_t BRD_SM_ControlSetDDRC_poison(uint32_t ctrlId, uint32_t numVal, const uint32_t *val)
{
#if 0 /*for testing purposes*/
    for(int i=0; i<numVal && i<SMT_BUFFER_PAYLOAD; i++)
        val[i]=i;
    return SM_ERR_SUCCESS;
#endif

    const struct ddrPoisoning *data = (const struct ddrPoisoning *)val;

    Write32(BASEADDR + ERR_EN_OFF, data->err_en);
    Write32(BASEADDR + DATA_ERR_INJECT_HI_OFF, data->data_err_inject_hi);
    Write32(BASEADDR + DATA_ERR_INJECT_LO_OFF, data->data_err_inject_lo);
    Write32(BASEADDR + ERR_INJECT_OFF, data->err_inject);
    Write32(BASEADDR + ADDR_ERR_INJ_OFF, data->addr_err_inj);
    Write32(BASEADDR + EXT_ADDR_ERR_INJ_OFF, data->ext_addr_err_inj);
    Write32(BASEADDR + CAPTURE_EXT_DATA_HI_OFF, data->capture_ext_data_hi);
    Write32(BASEADDR + CAPTURE_EXT_DATA_LO_OFF, data->capture_ext_data_lo);
    Write32(BASEADDR + CAPTURE_DATA_HI_OFF, data->capture_data_hi);
    Write32(BASEADDR + CAPTURE_DATA_LO_OFF, data->capture_data_lo);
    Write32(BASEADDR + CAPTURE_ECC_OFF, data->capture_ecc);
    Write32(BASEADDR + ERR_DETECT_OFF, data->err_detect);
    Write32(BASEADDR + ERR_DISABLE_OFF, data->err_disable);
    Write32(BASEADDR + ERR_INT_EN_OFF, data->err_int_en);
    Write32(BASEADDR + CAPTURE_ATTRIBUTES_OFF, data->capture_attributes);
    Write32(BASEADDR + CAPTURE_ADDRESS_OFF, data->capture_address);
    Write32(BASEADDR + CAPTURE_EXT_ADDRESS_OFF, data->capture_ext_address);
    Write32(BASEADDR + ERR_SBE_OFF, data->err_sbe);

    return SM_ERR_SUCCESS;
}

int32_t BRD_SM_ControlGetDDRC_poison(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn)
{
    // todo
    numRtn[0] = sizeof(struct ddrPoisoning) / sizeof(uint32_t);

    struct ddrPoisoning *data = (struct ddrPoisoning *)rtn;

    data->err_en = Read32(BASEADDR + ERR_EN_OFF);
    data->data_err_inject_hi = Read32(BASEADDR + DATA_ERR_INJECT_HI_OFF);
    data->data_err_inject_lo = Read32(BASEADDR + DATA_ERR_INJECT_LO_OFF);
    data->err_inject = Read32(BASEADDR + ERR_INJECT_OFF);
    data->addr_err_inj = Read32(BASEADDR + ADDR_ERR_INJ_OFF);
    data->ext_addr_err_inj = Read32(BASEADDR + EXT_ADDR_ERR_INJ_OFF);
    data->capture_ext_data_hi = Read32(BASEADDR + CAPTURE_EXT_DATA_HI_OFF);
    data->capture_ext_data_lo = Read32(BASEADDR + CAPTURE_EXT_DATA_LO_OFF);
    data->capture_data_hi = Read32(BASEADDR + CAPTURE_DATA_HI_OFF);
    data->capture_data_lo = Read32(BASEADDR + CAPTURE_DATA_LO_OFF);
    data->capture_ecc = Read32(BASEADDR + CAPTURE_ECC_OFF);
    data->err_detect = Read32(BASEADDR + ERR_DETECT_OFF);
    data->err_disable = Read32(BASEADDR + ERR_DISABLE_OFF);
    data->err_int_en = Read32(BASEADDR + ERR_INT_EN_OFF);
    data->capture_attributes = Read32(BASEADDR + CAPTURE_ATTRIBUTES_OFF);
    data->capture_address = Read32(BASEADDR + CAPTURE_ADDRESS_OFF);
    data->capture_ext_address = Read32(BASEADDR + CAPTURE_EXT_ADDRESS_OFF);
    data->err_sbe = Read32(BASEADDR + ERR_SBE_OFF);

    return SM_ERR_SUCCESS;
}