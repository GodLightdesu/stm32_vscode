void setBoot0(void) {
  // 檢查並設定 BOOT0 選項位元組
  FLASH_OBProgramInitTypeDef OBInit;

  // 讀取當前選項位元組
  HAL_FLASHEx_OBGetConfig(&OBInit);

  // 檢查是否需要修改 BOOT0 設定
  uint32_t currentUserConfig = OBInit.USERConfig;

  // 檢查 nSWBOOT0 和 nBOOT0 位元
  if ((currentUserConfig & FLASH_OPTR_nSWBOOT0) || !(currentUserConfig & FLASH_OPTR_nBOOT0))
  {
    // 需要設定：nSWBOOT0=0 (軟體控制) 和 nBOOT0=1 (BOOT0=0，從主快閃記憶體啟動)

    HAL_FLASH_Unlock();
    HAL_FLASH_OB_Unlock();

    OBInit.OptionType = OPTIONBYTE_USER;
    OBInit.USERType = OB_USER_nSWBOOT0 | OB_USER_nBOOT0;

    // 清除 nSWBOOT0 (設為0) 並設定 nBOOT0 (設為1)
    OBInit.USERConfig = (currentUserConfig & ~FLASH_OPTR_nSWBOOT0) | FLASH_OPTR_nBOOT0;

    if (HAL_FLASHEx_OBProgram(&OBInit) == HAL_OK)
    {
      HAL_FLASH_OB_Lock();
      HAL_FLASH_Lock();

      // 重新啟動以應用新的選項位元組
      HAL_FLASH_OB_Launch();
    }
    else
    {
      HAL_FLASH_OB_Lock();
      HAL_FLASH_Lock();
      Error_Handler();
    }
  }
}
