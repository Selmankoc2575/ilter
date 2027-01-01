#pragma once
// Nucleo'nun hazir saat ayari 8 MHz'i ST-Link'ten (mini USB tarafi) bekler. Kart yalniz E5V'den beslenince
// bu saat gec gelir ya da hic gelmez, program ekrani acamadan durur. Burada islemcinin kendi ic saati (HSI) kullanilir.
#if !defined(SIMULATOR)
extern "C" void SystemClock_Config(void){
  RCC_OscInitTypeDef o={};
  RCC_ClkInitTypeDef c={};
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  o.OscillatorType=RCC_OSCILLATORTYPE_HSI;
  o.HSIState=RCC_HSI_ON;
  o.HSICalibrationValue=RCC_HSICALIBRATION_DEFAULT;
  o.PLL.PLLState=RCC_PLL_ON;
  o.PLL.PLLSource=RCC_PLLSOURCE_HSI;
  o.PLL.PLLM=8;                         // 16 MHz / 8 = 2 MHz
  o.PLL.PLLN=100;                       // x100 = 200 MHz
  o.PLL.PLLP=RCC_PLLP_DIV2;             // /2 = 100 MHz, hazir ayarla ayni hiz
  o.PLL.PLLQ=4;
  if(HAL_RCC_OscConfig(&o)!=HAL_OK)return;            // olmazsa 16 MHz ile yavas da olsa calissin
  c.ClockType=RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  c.SYSCLKSource=RCC_SYSCLKSOURCE_PLLCLK;
  c.AHBCLKDivider=RCC_SYSCLK_DIV1;
  c.APB1CLKDivider=RCC_HCLK_DIV2;
  c.APB2CLKDivider=RCC_HCLK_DIV1;
  HAL_RCC_ClockConfig(&c,FLASH_LATENCY_3);
}
#endif
// Elektrik yeni geldiyse besleme otursun, sonra bir kez reset at: ekranin reset ucu da ayni hatta,
// boylece USB'yi takip cikarmanin yaptigi isi kart kendisi yapar. Ikinci geliste bayrak temizdir, dongu olmaz.
uint32_t acilisNedeni=0;                                // 1 guc verildi, 2 voltaj dustu, 3 program hatasi, 4 yeniden baslatildi
#if !defined(SIMULATOR)
static uint32_t nedenIz[2] __attribute__((section(".noinit")));      // yazilimla resette silinmez
#endif
void ilkElektrik(){
#if !defined(SIMULATOR)
  const bool yeni=__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST);
  acilisNedeni=yeni?1:__HAL_RCC_GET_FLAG(RCC_FLAG_BORRST)?2:__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST)||__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST)?3:4;
  if(nedenIz[0]==0x49C7A11E&&!yeni)acilisNedeni=nedenIz[1];
  nedenIz[0]=yeni?0x49C7A11E:0;nedenIz[1]=acilisNedeni;
  __HAL_RCC_CLEAR_RESET_FLAGS();
  if(yeni){delay(600);NVIC_SystemReset();}
#endif
}
