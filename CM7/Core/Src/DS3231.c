#include "DS3231.h"


int bcd_to_dec(unsigned char bcd) 
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

unsigned char dec_to_bcd(int dec) 
{
    return ((dec / 10) << 4) | (dec % 10);
}

__uint8_t DS3231_SetTime(I2C_HandleTypeDef *hi2c)
{
    __uint8_t ret = 0;
    unsigned char SettingTime_au8[8] = {0x00};

    // Set pointer to register 0x00
    SettingTime_au8[0] = SETTING_TIME;

    // Fill in time and date (BCD format)
    SettingTime_au8[1] = dec_to_bcd(SETTING_SECOND);  // Seconds
    SettingTime_au8[2] = dec_to_bcd(SETTING_MINUTE);  // Minutes
    SettingTime_au8[3] = dec_to_bcd(SETTING_HOUR);  // Hours (24H mode)
    SettingTime_au8[4] = dec_to_bcd(SETTING_DAY_OF_WEEK);   // Day of week (1–7)
    SettingTime_au8[5] = dec_to_bcd(SETTING_DATE);   // Date (day of month)
    SettingTime_au8[6] = dec_to_bcd(SETTING_MONTH);   // Month
    SettingTime_au8[7] = dec_to_bcd(SETTING_YEAR);  // Year (2024)

    // Write 7 bytes to registers 0x00–0x06
    HAL_I2C_Mem_Write(hi2c, DS3231_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, SettingTime_au8, 7, HAL_MAX_DELAY);

    return ret;
}

__uint8_t DS3231_GetTime(I2C_HandleTypeDef *hi2c, DS3231_st *GettingTime_st) 
{
    // Set register pointer to 0x00
    unsigned char buf[7];

    __uint8_t ret = 0;


    ret = HAL_I2C_Mem_Read(hi2c, DS3231_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, buf, 7, HAL_MAX_DELAY);

    GettingTime_st->seconds      = bcd_to_dec(buf[0] & 0x7F);
    GettingTime_st->minutes      = bcd_to_dec(buf[1]);
    GettingTime_st->hours        = bcd_to_dec(buf[2] & 0x3F);
    GettingTime_st->dayOfWeek    = bcd_to_dec(buf[3]);  // Day of week
    GettingTime_st->date         = bcd_to_dec(buf[4]);  // Day of month
    GettingTime_st->month        = bcd_to_dec(buf[5] ); // Month
    GettingTime_st->year         = bcd_to_dec(buf[6]);

   // printf("Date: %02d/%02d/20%02d\n", date, month, year);
   // printf("Time: %02d:%02d:%02d\n", hours, minutes, seconds);
   return ret;

}
