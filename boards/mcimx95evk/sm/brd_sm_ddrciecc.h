#ifndef BRD_SM_DDRCIECC_H
#define BRD_SM_DDRCIECC_H

#include "sm.h"
#include "dev_sm.h"

 struct ddrPoisoning{
    uint32_t
        err_en,
        data_err_inject_hi,
        data_err_inject_lo,
        err_inject,
        addr_err_inj,
        ext_addr_err_inj,
        capture_ext_data_hi,
        capture_ext_data_lo,
        capture_data_hi,
        capture_data_lo,
        capture_ecc,
        err_detect,
        err_disable,
        err_int_en,
        capture_attributes,
        capture_address,
        capture_ext_address,
        err_sbe;
 };

//  /*Set up the DDRC with parameters for DDR poisoning
//  By definition the SM cannot touch the dram regions reserved to the a53, so a memory
//  write operation to the target address needs to be initiated by the kernel*/
//  int32_t BRD_SM_ControlSetDDRC_poison(uint32_t ctrlId, uint32_t numVal, const uint32_t *val);

 /* Reads back the contenta of the DDRC and returns as a struct */
 int32_t BRD_SM_ControlGetDDRC_poison(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn);

 struct ddrcOp
 {
     enum
     {
         set,
         select
     } op;
     uint32_t regOffset;
     uint32_t value;
 };

 /*sets a register to a value, or selects a register for the get function*/
 int32_t BRD_SM_ControlSetDDRC(uint32_t ctrlId, uint32_t numVal, const uint32_t *val);

 /*returns the offset and the value of a register previouslly selected*/
 int32_t BRD_SM_ControlGetDDRC(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn);

  /*sets a register to a value, or selects a register for the get function*/
 int32_t BRD_SM_ControlSetDDRCsel(uint32_t ctrlId, uint32_t numVal, const uint32_t *val);

 /*returns the offset and the value of a register previouslly selected*/
 int32_t BRD_SM_ControlGetDDRCsel(uint32_t ctrlId, uint32_t *numRtn, uint32_t *rtn);

#endif

 /**

  Note for the future:

  One of the objectives of exposing the ddrc-ecc registers is that we should be able
  to execute a ddr poisonig test. Theoretically, that can be accomplished by passing
  multipe SCMI messages to set up everything.

  But another interestinng way of going it is by instead of passing a u32, we can pass
  a struct with information on how to execute the test. Furthermore, passing structs
  would also remove the need for the sel functions, by casting the pointer into the
  structure.


  *
  */
