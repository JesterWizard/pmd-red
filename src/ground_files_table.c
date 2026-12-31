#include "global.h"
#include "globaldata.h"
#include "ground_files_table.h"

extern const u8 gFileA01P01[];
extern const u8 gFileA01P01c[];
extern const u8 gFileA01P01m[];
extern const u8 gFileA01P02[];
extern const u8 gFileA02P01[];
extern const u8 gFileA02P01c[];
extern const u8 gFileA02P01m[];
extern const u8 gFileA02P02[];
extern const u8 gFileA02P02c[];
extern const u8 gFileA02P02m[];
extern const u8 gFileA02P03[];
extern const u8 gFileA02P03c[];
extern const u8 gFileA02P03m[];
extern const u8 gFileA02P04[];
extern const u8 gFileA02P04c[];
extern const u8 gFileA02P04m[];
extern const u8 gFileA03P01[];
extern const u8 gFileA03P01c[];
extern const u8 gFileA03P01m[];
extern const u8 gFileA03P02[];
extern const u8 gFileA03P03[];
extern const u8 gFileA03P03c[];
extern const u8 gFileA03P03m[];
extern const u8 gFileA04P01[];
extern const u8 gFileA04P011[];
extern const u8 gFileA04P01c[];
extern const u8 gFileA04P01m[];
extern const u8 gFileA04P02[];
extern const u8 gFileA04P02c[];
extern const u8 gFileA04P02m[];
extern const u8 gFileA04P03[];
extern const u8 gFileA04P03c[];
extern const u8 gFileA04P03m[];
extern const u8 gFileA04P04[];
extern const u8 gFileA04P04c[];
extern const u8 gFileA04P04m[];
extern const u8 gFileA05P01[];
extern const u8 gFileA05P011[];
extern const u8 gFileA05P01c[];
extern const u8 gFileA05P01m[];
extern const u8 gFileA05P02[];
extern const u8 gFileA05P02c[];
extern const u8 gFileA05P02m[];
extern const u8 gFileA05P03[];
extern const u8 gFileA05P03c[];
extern const u8 gFileA05P03m[];
extern const u8 gFileB01P01A[];
extern const u8 gFileB01P01A1[];
extern const u8 gFileB01P01Ac[];
extern const u8 gFileB01P01Am[];
extern const u8 gFileB01P01B[];
extern const u8 gFileB01P01B3[];
extern const u8 gFileB01P01Bc[];
extern const u8 gFileB01P01Bm[];
extern const u8 gFileB01P01C[];
extern const u8 gFileB01P01Cc[];
extern const u8 gFileB01P01Cm[];
extern const u8 gFileB01P02A[];
extern const u8 gFileB01P02Am[];
extern const u8 gFileB01P02Bm[];
extern const u8 gFileB01P02C[];
extern const u8 gFileB01P02Cc[];
extern const u8 gFileB01P02Cm[];
extern const u8 gFileB01P02c[];
extern const u8 gFileB02P01B[];
extern const u8 gFileB02P01B3[];
extern const u8 gFileB02P01C[];
extern const u8 gFileB02P01Cc[];
extern const u8 gFileB02P01Cm[];
extern const u8 gFileB03P01B[];
extern const u8 gFileB03P01B3[];
extern const u8 gFileB03P01C[];
extern const u8 gFileB03P01Cc[];
extern const u8 gFileB03P01Cm[];
extern const u8 gFileB04P01B[];
extern const u8 gFileB04P01B3[];
extern const u8 gFileB04P01C[];
extern const u8 gFileB04P01Cc[];
extern const u8 gFileB04P01Cm[];
extern const u8 gFileB05P01A[];
extern const u8 gFileB05P01Ac[];
extern const u8 gFileB05P01Am[];
extern const u8 gFileB05P01B[];
extern const u8 gFileB05P01B3[];
extern const u8 gFileB05P01Bc[];
extern const u8 gFileB05P01Bm[];
extern const u8 gFileB05P01C[];
extern const u8 gFileB05P01Cc[];
extern const u8 gFileB05P01Cm[];
extern const u8 gFileB05P02A[];
extern const u8 gFileB05P02Am[];
extern const u8 gFileB05P02Bm[];
extern const u8 gFileB05P02C[];
extern const u8 gFileB05P02Cc[];
extern const u8 gFileB05P02Cm[];
extern const u8 gFileB05P02c[];
extern const u8 gFileB06P01B[];
extern const u8 gFileB06P01B3[];
extern const u8 gFileB06P01C[];
extern const u8 gFileB06P01Cc[];
extern const u8 gFileB07P01B[];
extern const u8 gFileB07P01B3[];
extern const u8 gFileB07P01C[];
extern const u8 gFileB07P01Cc[];
extern const u8 gFileB07P01Cm[];
extern const u8 gFileB08P01B[];
extern const u8 gFileB08P01B3[];
extern const u8 gFileB08P01C[];
extern const u8 gFileB08P01Cc[];
extern const u8 gFileB09P01A[];
extern const u8 gFileB09P01A1[];
extern const u8 gFileB09P01Ac[];
extern const u8 gFileB09P01Am[];
extern const u8 gFileB09P01B[];
extern const u8 gFileB09P01B1[];
extern const u8 gFileB09P01B3[];
extern const u8 gFileB09P01Bc[];
extern const u8 gFileB09P01Bm[];
extern const u8 gFileB09P01C[];
extern const u8 gFileB09P01C1[];
extern const u8 gFileB09P01Cc[];
extern const u8 gFileB09P01Cm[];
extern const u8 gFileB09P021[];
extern const u8 gFileB09P02A[];
extern const u8 gFileB09P02Am[];
extern const u8 gFileB09P02Bm[];
extern const u8 gFileB09P02C[];
extern const u8 gFileB09P02C1[];
extern const u8 gFileB09P02Cc[];
extern const u8 gFileB09P02Cm[];
extern const u8 gFileB09P02c[];
extern const u8 gFileB10P01A[];
extern const u8 gFileB10P01B[];
extern const u8 gFileB10P01B3[];
extern const u8 gFileB10P01C[];
extern const u8 gFileB10P01Cc[];
extern const u8 gFileB10P01Cm[];
extern const u8 gFileB11P01B[];
extern const u8 gFileB11P01B3[];
extern const u8 gFileB11P01C[];
extern const u8 gFileB11P01C1[];
extern const u8 gFileB11P01Cc[];
extern const u8 gFileB11P01Cm[];
extern const u8 gFileB12P01A[];
extern const u8 gFileB12P01Ac[];
extern const u8 gFileB12P01Am[];
extern const u8 gFileB12P01B[];
extern const u8 gFileB12P01B3[];
extern const u8 gFileB12P01Bc[];
extern const u8 gFileB12P01Bm[];
extern const u8 gFileB12P01C[];
extern const u8 gFileB12P01Cc[];
extern const u8 gFileB12P01Cm[];
extern const u8 gFileB12P02A[];
extern const u8 gFileB12P02Am[];
extern const u8 gFileB12P02Bm[];
extern const u8 gFileB12P02C[];
extern const u8 gFileB12P02Cc[];
extern const u8 gFileB12P02Cm[];
extern const u8 gFileB12P02c[];
extern const u8 gFileB13P01B[];
extern const u8 gFileB13P01B3[];
extern const u8 gFileB13P01C[];
extern const u8 gFileB13P01Cc[];
extern const u8 gFileB13P01Cm[];
extern const u8 gFileB14P01A[];
extern const u8 gFileB14P01Ac[];
extern const u8 gFileB14P01Am[];
extern const u8 gFileB14P01B[];
extern const u8 gFileB14P01B3[];
extern const u8 gFileB14P01Bc[];
extern const u8 gFileB14P01Bm[];
extern const u8 gFileB14P01C[];
extern const u8 gFileB14P01Cc[];
extern const u8 gFileB14P01Cm[];
extern const u8 gFileB14P02A[];
extern const u8 gFileB14P02Am[];
extern const u8 gFileB14P02Bm[];
extern const u8 gFileB14P02C[];
extern const u8 gFileB14P02Cc[];
extern const u8 gFileB14P02Cm[];
extern const u8 gFileB14P02c[];
extern const u8 gFileB15P01B[];
extern const u8 gFileB15P01B3[];
extern const u8 gFileB15P01C[];
extern const u8 gFileB15P01Cc[];
extern const u8 gFileB15P01Cm[];
extern const u8 gFileB16P01B[];
extern const u8 gFileB16P01B3[];
extern const u8 gFileB16P01C[];
extern const u8 gFileB16P01Cc[];
extern const u8 gFileB16P01Cm[];
extern const u8 gFileD01P01[];
extern const u8 gFileD01P01c[];
extern const u8 gFileD01P01m[];
extern const u8 gFileD01P02[];
extern const u8 gFileD01P02c[];
extern const u8 gFileD01P02m[];
extern const u8 gFileD02P01[];
extern const u8 gFileD02P01c[];
extern const u8 gFileD02P01m[];
extern const u8 gFileD02P02m[];
extern const u8 gFileD03P01[];
extern const u8 gFileD03P01c[];
extern const u8 gFileD03P01m[];
extern const u8 gFileD03P02[];
extern const u8 gFileD03P02c[];
extern const u8 gFileD03P02m[];
extern const u8 gFileD04P01[];
extern const u8 gFileD04P01c[];
extern const u8 gFileD04P01m[];
extern const u8 gFileD04P02[];
extern const u8 gFileD04P02c[];
extern const u8 gFileD04P02m[];
extern const u8 gFileD05P01[];
extern const u8 gFileD05P01c[];
extern const u8 gFileD05P01m[];
extern const u8 gFileD05P02m[];
extern const u8 gFileD06P01[];
extern const u8 gFileD06P01c[];
extern const u8 gFileD06P01m[];
extern const u8 gFileD06P02m[];
extern const u8 gFileD06P03[];
extern const u8 gFileD06P03c[];
extern const u8 gFileD06P03m[];
extern const u8 gFileD07P01[];
extern const u8 gFileD07P01c[];
extern const u8 gFileD07P01m[];
extern const u8 gFileD08P01[];
extern const u8 gFileD08P01c[];
extern const u8 gFileD08P01m[];
extern const u8 gFileD09P01[];
extern const u8 gFileD09P01c[];
extern const u8 gFileD09P01m[];
extern const u8 gFileD09P03[];
extern const u8 gFileD09P03c[];
extern const u8 gFileD09P03m[];
extern const u8 gFileD10P01c[];
extern const u8 gFileD10P01m[];
extern const u8 gFileD10P03[];
extern const u8 gFileD10P03c[];
extern const u8 gFileD10P03m[];
extern const u8 gFileD11P01[];
extern const u8 gFileD11P01c[];
extern const u8 gFileD11P01m[];
extern const u8 gFileD11P03[];
extern const u8 gFileD11P03c[];
extern const u8 gFileD11P03m[];
extern const u8 gFileD12P01[];
extern const u8 gFileD12P01c[];
extern const u8 gFileD12P01m[];
extern const u8 gFileD12P04[];
extern const u8 gFileD12P04c[];
extern const u8 gFileD12P04m[];
extern const u8 gFileD13P01[];
extern const u8 gFileD13P01c[];
extern const u8 gFileD13P01m[];
extern const u8 gFileD13P03[];
extern const u8 gFileD13P03c[];
extern const u8 gFileD13P03m[];
extern const u8 gFileD14P01[];
extern const u8 gFileD14P01c[];
extern const u8 gFileD14P01m[];
extern const u8 gFileD15P01[];
extern const u8 gFileD15P01c[];
extern const u8 gFileD15P01m[];
extern const u8 gFileD16P01m[];
extern const u8 gFileD17P01m[];
extern const u8 gFileD18P01m[];
extern const u8 gFileD19P01[];
extern const u8 gFileD19P01c[];
extern const u8 gFileD19P01m[];
extern const u8 gFileD20P01m[];
extern const u8 gFileD21P01[];
extern const u8 gFileD21P01c[];
extern const u8 gFileD21P01m[];
extern const u8 gFileD22P01[];
extern const u8 gFileD22P01c[];
extern const u8 gFileD22P01m[];
extern const u8 gFileD23P01m[];
extern const u8 gFileD24P01[];
extern const u8 gFileD24P01c[];
extern const u8 gFileD24P01m[];
extern const u8 gFileD24P02[];
extern const u8 gFileD24P02c[];
extern const u8 gFileD24P02m[];
extern const u8 gFileD25P01m[];
extern const u8 gFileH01P01[];
extern const u8 gFileH01P01W[];
extern const u8 gFileH01P01W1[];
extern const u8 gFileH01P01Wc[];
extern const u8 gFileH01P01Wm[];
extern const u8 gFileH01P01c[];
extern const u8 gFileH01P01m[];
extern const u8 gFileH01P02[];
extern const u8 gFileH01P02c[];
extern const u8 gFileH01P02m[];
extern const u8 gFileH01P03[];
extern const u8 gFileH01P03c[];
extern const u8 gFileH01P03m[];
extern const u8 gFileH02P01[];
extern const u8 gFileH02P01W1[];
extern const u8 gFileH02P01Wc[];
extern const u8 gFileH02P01Wm[];
extern const u8 gFileH02P01c[];
extern const u8 gFileH02P01m[];
extern const u8 gFileH02P02[];
extern const u8 gFileH02P02Wc[];
extern const u8 gFileH02P02Wm[];
extern const u8 gFileH02P02c[];
extern const u8 gFileH02P02m[];
extern const u8 gFileH02P03[];
extern const u8 gFileH02P03W[];
extern const u8 gFileH02P03W1[];
extern const u8 gFileH02P03Wc[];
extern const u8 gFileH02P03Wm[];
extern const u8 gFileH02P03c[];
extern const u8 gFileH02P03m[];
extern const u8 gFileH03P01[];
extern const u8 gFileH03P01c[];
extern const u8 gFileH03P01m[];
extern const u8 gFileH04P01[];
extern const u8 gFileH04P01c[];
extern const u8 gFileH04P01m[];
extern const u8 gFileH04P02[];
extern const u8 gFileH04P02c[];
extern const u8 gFileH04P02m[];
extern const u8 gFileH05P01[];
extern const u8 gFileH05P01c[];
extern const u8 gFileH05P01m[];
extern const u8 gFileH05P02[];
extern const u8 gFileH05P02c[];
extern const u8 gFileH05P02m[];
extern const u8 gFileH06P01[];
extern const u8 gFileH06P01c[];
extern const u8 gFileH06P01m[];
extern const u8 gFileH06P02[];
extern const u8 gFileH06P02c[];
extern const u8 gFileH06P02m[];
extern const u8 gFileH06P03[];
extern const u8 gFileH06P03c[];
extern const u8 gFileH06P03m[];
extern const u8 gFileH06P04[];
extern const u8 gFileH06P04c[];
extern const u8 gFileH06P04m[];
extern const u8 gFileH06P05[];
extern const u8 gFileH06P051[];
extern const u8 gFileH06P05c[];
extern const u8 gFileH06P05m[];
extern const u8 gFileH06P06[];
extern const u8 gFileH06P06c[];
extern const u8 gFileH06P06m[];
extern const u8 gFileH07P01[];
extern const u8 gFileH07P01c[];
extern const u8 gFileH07P01m[];
extern const u8 gFileH07P02[];
extern const u8 gFileH07P02c[];
extern const u8 gFileH07P02m[];
extern const u8 gFileH07P03[];
extern const u8 gFileH07P03c[];
extern const u8 gFileH07P03m[];
extern const u8 gFileH07P04[];
extern const u8 gFileH07P04W[];
extern const u8 gFileH07P04W1[];
extern const u8 gFileH07P04Wc[];
extern const u8 gFileH07P04Wm[];
extern const u8 gFileH07P04c[];
extern const u8 gFileH07P04m[];
extern const u8 gFileH07P05[];
extern const u8 gFileH07P05c[];
extern const u8 gFileH07P05m[];
extern const u8 gFileH07P06[];
extern const u8 gFileH07P06c[];
extern const u8 gFileH07P06m[];
extern const u8 gFileH07P07[];
extern const u8 gFileH07P07c[];
extern const u8 gFileH07P07m[];
extern const u8 gFileH07P08[];
extern const u8 gFileH07P08c[];
extern const u8 gFileH07P08m[];
extern const u8 gFileH08P01[];
extern const u8 gFileH08P011[];
extern const u8 gFileH08P01c[];
extern const u8 gFileH08P01m[];
extern const u8 gFileH09P01[];
extern const u8 gFileH09P01c[];
extern const u8 gFileH09P01m[];
extern const u8 gFileH09P02[];
extern const u8 gFileH09P02c[];
extern const u8 gFileH09P02m[];
extern const u8 gFileH10P01[];
extern const u8 gFileH10P01c[];
extern const u8 gFileH10P01m[];
extern const u8 gFileH10P02[];
extern const u8 gFileH10P02c[];
extern const u8 gFileH10P02m[];
extern const u8 gFileH11P01[];
extern const u8 gFileH11P01c[];
extern const u8 gFileH11P01m[];
extern const u8 gFileH12P01[];
extern const u8 gFileH12P011[];
extern const u8 gFileH12P01c[];
extern const u8 gFileH12P01m[];
extern const u8 gFileH13P01[];
extern const u8 gFileH13P011[];
extern const u8 gFileH13P01c[];
extern const u8 gFileH13P01m[];
extern const u8 gFileH13P02[];
extern const u8 gFileH13P02c[];
extern const u8 gFileH13P02m[];
extern const u8 gFileH13P03[];
extern const u8 gFileH13P03c[];
extern const u8 gFileH13P03m[];
extern const u8 gFileH13P04[];
extern const u8 gFileH13P04c[];
extern const u8 gFileH13P04m[];
extern const u8 gFileH14P01[];
extern const u8 gFileH14P01c[];
extern const u8 gFileH14P01m[];
extern const u8 gFileH15P01[];
extern const u8 gFileH15P01c[];
extern const u8 gFileH15P01m[];
extern const u8 gFileH16P01[];
extern const u8 gFileH16P01c[];
extern const u8 gFileH16P01m[];
extern const u8 gFileH17P01[];
extern const u8 gFileH17P01W[];
extern const u8 gFileH17P01W1[];
extern const u8 gFileH17P01Wc[];
extern const u8 gFileH17P01Wm[];
extern const u8 gFileH17P01c[];
extern const u8 gFileH17P01m[];
extern const u8 gFileH18P01[];
extern const u8 gFileH18P011[];
extern const u8 gFileH18P01c[];
extern const u8 gFileH18P01m[];
extern const u8 gFileH19P01[];
extern const u8 gFileH19P011[];
extern const u8 gFileH19P01W[];
extern const u8 gFileH19P01Wc[];
extern const u8 gFileH19P01Wm[];
extern const u8 gFileH19P01c[];
extern const u8 gFileH19P01m[];
extern const u8 gFileH20P01[];
extern const u8 gFileH20P01c[];
extern const u8 gFileH20P01m[];
extern const u8 gFileH21P01[];
extern const u8 gFileH21P01m[];
extern const u8 gFileH21P02[];
extern const u8 gFileH21P02m[];
extern const u8 gFileH21c[];
extern const u8 gFileH22P01[];
extern const u8 gFileH22P01c[];
extern const u8 gFileH22P01m[];
extern const u8 gFileH23P01[];
extern const u8 gFileH23P011[];
extern const u8 gFileH23P01c[];
extern const u8 gFileH23P01m[];
extern const u8 gFileH24P01[];
extern const u8 gFileH24P01c[];
extern const u8 gFileH24P01m[];
extern const u8 gFileH25P01[];
extern const u8 gFileH25P01c[];
extern const u8 gFileH25P01m[];
extern const u8 gFileH26P01[];
extern const u8 gFileH26P01c[];
extern const u8 gFileH26P01m[];
extern const u8 gFileH27P01[];
extern const u8 gFileH27P01c[];
extern const u8 gFileH27P01m[];
extern const u8 gFileH28P01[];
extern const u8 gFileH28P01c[];
extern const u8 gFileH28P01m[];
extern const u8 gFileH28P02[];
extern const u8 gFileH28P02c[];
extern const u8 gFileH28P02m[];
extern const u8 gFileH29P01[];
extern const u8 gFileH29P01c[];
extern const u8 gFileH29P01m[];
extern const u8 gFileH29P02[];
extern const u8 gFileH29P021[];
extern const u8 gFileH29P02c[];
extern const u8 gFileH29P02m[];
extern const u8 gFileH29P03[];
extern const u8 gFileH29P03W[];
extern const u8 gFileH29P03Wc[];
extern const u8 gFileH29P03Wm[];
extern const u8 gFileH29P03c[];
extern const u8 gFileH29P03m[];
extern const u8 gFileH29P04[];
extern const u8 gFileH29P04c[];
extern const u8 gFileH29P04m[];
extern const u8 gFileS01[];
extern const u8 gFileS02[];
extern const u8 gFileS02c[];
extern const u8 gFileS02m[];
extern const u8 gFileS03[];
extern const u8 gFileS03c[];
extern const u8 gFileS03m[];
extern const u8 gFileS04[];
extern const u8 gFileS04c[];
extern const u8 gFileS04m[];
extern const u8 gFileS05[];
extern const u8 gFileS05c[];
extern const u8 gFileS05m[];
extern const u8 gFileS06[];
extern const u8 gFileS06c[];
extern const u8 gFileS06m[];
extern const u8 gFileT00P01[];
extern const u8 gFileT00P01c[];
extern const u8 gFileT00P01m[];
extern const u8 gFileT01P01[];
extern const u8 gFileT01P011[];
extern const u8 gFileT01P01c[];
extern const u8 gFileT01P01m[];
extern const u8 gFileT01P021[];
extern const u8 gFileT01P02A[];
extern const u8 gFileT01P02Am[];
extern const u8 gFileT01P02Bm[];
extern const u8 gFileT01P02c[];
extern const u8 gFileT01P03[];
extern const u8 gFileT01P031[];
extern const u8 gFileT01P03c[];
extern const u8 gFileT01P03m[];
extern const u8 gFileT01P04[];
extern const u8 gFileT01P04c[];
extern const u8 gFileT01P04m[];
extern const u8 gFileT01P05[];
extern const u8 gFileT01P05c[];
extern const u8 gFileT01P05m[];
extern const u8 gFileT01P06[];
extern const u8 gFileT01P06c[];
extern const u8 gFileT01P06m[];
extern const u8 gFileT01P07[];
extern const u8 gFileT01P07W[];
extern const u8 gFileT01P07Wc[];
extern const u8 gFileT01P07Wm[];
extern const u8 gFileT01P07c[];
extern const u8 gFileT01P07m[];
extern const u8 gFileT01P08[];
extern const u8 gFileT01P08c[];
extern const u8 gFileT01P08m[];
extern const u8 gFileW01[];
extern const u8 gFileW01c[];
extern const u8 gFileW01m[];
extern const u8 gFileW03P01[];
extern const u8 gFileW03P011[];
extern const u8 gFileW03P01c[];
extern const u8 gFileW03P01m[];
extern const u8 gFileW03P021[];
extern const u8 gFileW03P031[];
extern const u8 gFileW03P03c[];
extern const u8 gFileW03P03m[];
extern const u8 gFileW04[];
extern const u8 gFileW041[];
extern const u8 gFileW04c[];
extern const u8 gFileW04m[];
extern const u8 gFileW05[];
extern const u8 gFileW05c[];
extern const u8 gFileW05m[];
extern const u8 gFileW06[];
extern const u8 gFileW06c[];
extern const u8 gFileW06m[];

#ifdef SKY_STORY
extern const u8 gFileED0111A[];
extern const u8 gFileED0111Ac[];
extern const u8 gFileED0111Am[];
extern const u8 gFileED0111B[];
extern const u8 gFileED0111Bc[];
extern const u8 gFileED0111Bm[];
extern const u8 gFileED0141A[];
extern const u8 gFileED0141Ac[];
extern const u8 gFileED0141Am[];
extern const u8 gFileED0211A[];
extern const u8 gFileED0211Ac[];
extern const u8 gFileED0211Am[];
extern const u8 gFileED0231A[];
extern const u8 gFileED0231Ac[];
extern const u8 gFileED0231Am[];
extern const u8 gFileED0311A[];
extern const u8 gFileED0311Ac[];
extern const u8 gFileED0311Am[];
extern const u8 gFileED0341A[];
extern const u8 gFileED0341Ac[];
extern const u8 gFileED0341Am[];
extern const u8 gFileEG0101A[];
extern const u8 gFileEG0101A1[];
extern const u8 gFileEG0101Ac[];
extern const u8 gFileEG0101Am[];
extern const u8 gFileEG0101B[];
extern const u8 gFileEG0101B1[];
extern const u8 gFileEG0101B2m[];
extern const u8 gFileEG0101Bc[];
extern const u8 gFileEG0101Bm[];
extern const u8 gFileEG0102A[];
extern const u8 gFileEG0102Ac[];
extern const u8 gFileEG0102Am[];
extern const u8 gFileEG0103A[];
extern const u8 gFileEG0103Ac[];
extern const u8 gFileEG0103Am[];
extern const u8 gFileEG0104A[];
extern const u8 gFileEG0104A2m[];
extern const u8 gFileEG0104Ac[];
extern const u8 gFileEG0104Am[];
extern const u8 gFileEG0104C[];
extern const u8 gFileEG0104Cc[];
extern const u8 gFileEG0104Cm[];
extern const u8 gFileEG0105A[];
extern const u8 gFileEG0105A1[];
extern const u8 gFileEG0105Ac[];
extern const u8 gFileEG0105Am[];
extern const u8 gFileEG0105C[];
extern const u8 gFileEG0105C1[];
extern const u8 gFileEG0105Cc[];
extern const u8 gFileEG0105Cm[];
extern const u8 gFileEG0106B[];
extern const u8 gFileEG0106Bc[];
extern const u8 gFileEG0106Bm[];
extern const u8 gFileEG0107A[];
extern const u8 gFileEG0107Ac[];
extern const u8 gFileEG0107Am[];
extern const u8 gFileEG0107C[];
extern const u8 gFileEG0107CS[];
extern const u8 gFileEG0108A[];
extern const u8 gFileEG0108Ac[];
extern const u8 gFileEG0108Am[];
extern const u8 gFileEG0109A[];
extern const u8 gFileEG0109Ac[];
extern const u8 gFileEG0109Am[];
extern const u8 gFileEG0110A[];
extern const u8 gFileEG0110A1[];
extern const u8 gFileEG0110Ac[];
extern const u8 gFileEG0110Am[];
extern const u8 gFileEH0199A[];
extern const u8 gFileEH0199Ac[];
extern const u8 gFileEH0199Am[];
extern const u8 gFileEP0101A[];
extern const u8 gFileEP0101A1[];
extern const u8 gFileEP0101Ac[];
extern const u8 gFileEP0101Am[];
extern const u8 gFileEP0102A[];
extern const u8 gFileEP0102A1[];
extern const u8 gFileEP0102Ac[];
extern const u8 gFileEP0102Am[];
extern const u8 gFileEP1501A[];
extern const u8 gFileEP1501A1[];
extern const u8 gFileEP1501Ac[];
extern const u8 gFileEP1501Am[];
extern const u8 gFileET0101A[];
extern const u8 gFileET0101Ac[];
extern const u8 gFileET0101Am[];
extern const u8 gFileET0102A[];
extern const u8 gFileET0102A1[];
extern const u8 gFileET0102Ac[];
extern const u8 gFileET0102Am[];
extern const u8 gFileEV0101A[];
extern const u8 gFileEV0101A1[];
extern const u8 gFileEV0101Ac[];
extern const u8 gFileEV0101Am[];
extern const u8 gFileEV0104B[];
extern const u8 gFileEV0104Bc[];
extern const u8 gFileEV0104Bm[];
extern const u8 gFileEV0105B[];
extern const u8 gFileEV0105Bc[];
extern const u8 gFileEV0105Bm[];
extern const u8 gFileEV0107B[];
extern const u8 gFileEV0107Bc[];
extern const u8 gFileEV0107Bm[];
extern const u8 gFileEV0303A[];
extern const u8 gFileEV0303Ac[];
extern const u8 gFileEV0303Am[];
extern const u8 gFileEV0305C[];
extern const u8 gFileEV0305Cc[];
extern const u8 gFileEV0305Cm[];
extern const u8 gFileEV0306A[];
extern const u8 gFileEV0306Ac[];
extern const u8 gFileEV0306Am[];
extern const u8 gFileEV0307A[];
extern const u8 gFileEV0307Ac[];
extern const u8 gFileEV0307Am[];
extern const u8 gFileEV0308A[];
extern const u8 gFileEV0308Ac[];
extern const u8 gFileEV0308Am[];
extern const u8 gFileEV0309A[];
extern const u8 gFileEV0309Ac[];
extern const u8 gFileEV0309Am[];
extern const u8 gFileEV0311A[];
extern const u8 gFileEV0311Ac[];
extern const u8 gFileEV0311Am[];
extern const u8 gFileEV0312A[];
extern const u8 gFileEV0312Ac[];
extern const u8 gFileEV0312Am[];
extern const u8 gFileEV0203A[];
extern const u8 gFileEV0203Ac[];
extern const u8 gFileEV0203Am[];
extern const u8 gFileEV0208A[];
extern const u8 gFileEV0208Ac[];
extern const u8 gFileEV0208Am[];
extern const u8 gFileEV0401A[];
extern const u8 gFileEV0401Ac[];
extern const u8 gFileEV0401Am[];
extern const u8 gFileED0411A[];
extern const u8 gFileED0411Ac[];
extern const u8 gFileED0411Am[];
extern const u8 gFileED0411A1[];
extern const u8 gFileED0412A[];
extern const u8 gFileED0412Ac[];
extern const u8 gFileED0412Am[];
extern const u8 gFileED0431A[];
extern const u8 gFileED0431Ac[];
extern const u8 gFileED0431Am[];
extern const u8 gFileEP0201A[];
extern const u8 gFileEP0201Ac[];
extern const u8 gFileEP0201Am[];
extern const u8 gFileEV0501A[];
extern const u8 gFileEV0501Ac[];
extern const u8 gFileEV0501Am[];
extern const u8 gFileEV0502A[];
extern const u8 gFileEV0502Ac[];
extern const u8 gFileEV0502Am[];
extern const u8 gFileEV0503A[];
extern const u8 gFileEV0503Ac[];
extern const u8 gFileEV0503Am[];
extern const u8 gFileES0101A[];
extern const u8 gFileES0101Ac[];
extern const u8 gFileES0101Am[];
extern const u8 gFileES0201A[];
extern const u8 gFileES0201Ac[];
extern const u8 gFileES0201Am[];
extern const u8 gFileET0103A[];
extern const u8 gFileET0103Ac[];
extern const u8 gFileET0103Am[];
extern const u8 gFileED0511A[];
extern const u8 gFileED0511Ac[];
extern const u8 gFileED0511Am[];
extern const u8 gFileED0531A[];
extern const u8 gFileED0531Ac[];
extern const u8 gFileED0531Am[];
extern const u8 gFileEP0104A[];
extern const u8 gFileEP0104Ac[];
extern const u8 gFileEP0104Am[];
extern const u8 gFileED0611A[];
extern const u8 gFileED0611Ac[];
extern const u8 gFileED0611Am[];
extern const u8 gFileED0711A[];
extern const u8 gFileED0711Ac[];
extern const u8 gFileED0711Am[];
extern const u8 gFileED0811A[];
extern const u8 gFileED0811Ac[];
extern const u8 gFileED0811Am[];
extern const u8 gFileEP0301A[];
extern const u8 gFileEP0301Ac[];
extern const u8 gFileEP0301Am[];
extern const u8 gFileEP0301A1[];
extern const u8 gFileEV0904A[];
extern const u8 gFileEV0904Ac[];
extern const u8 gFileEV0904Am[];
extern const u8 gFileED0911A[];
extern const u8 gFileED0911Ac[];
extern const u8 gFileED0911Am[];
extern const u8 gFileED1021A[];
extern const u8 gFileED1021Ac[];
extern const u8 gFileED1021Am[];
extern const u8 gFileED1041A[];
extern const u8 gFileED1041Ac[];
extern const u8 gFileED1041Am[];
extern const u8 gFileEP0401C[];
extern const u8 gFileEP0401Cc[];
extern const u8 gFileEP0401Cm[];
extern const u8 gFileEV1001C[];
extern const u8 gFileEV1001C1[];
extern const u8 gFileEV1001Cc[];
extern const u8 gFileEV1001Cm[];
extern const u8 gFileEV1003C[];
extern const u8 gFileEV1003C1[];
extern const u8 gFileEV1003Cc[];
extern const u8 gFileEV1003Cm[];
extern const u8 gFileEG0101C[];
extern const u8 gFileEG0101Cc[];
extern const u8 gFileEG0101Cm[];
extern const u8 gFileED1111A[];
extern const u8 gFileED1111Ac[];
extern const u8 gFileED1111Am[];
extern const u8 gFileED1241A[];
extern const u8 gFileED1241Ac[];
extern const u8 gFileED1241Am[];
extern const u8 gFileED1311A[];
extern const u8 gFileED1311Ac[];
extern const u8 gFileED1311Am[];
extern const u8 gFileED1411A[];
extern const u8 gFileED1411Ac[];
extern const u8 gFileED1411Am[];
extern const u8 gFileEW0002Ac[];
extern const u8 gFileEW0002Am[];
extern const u8 gFileEW0003Ac[];
extern const u8 gFileEW0003Am[];
extern const u8 gFileED1412A[];
extern const u8 gFileED1412A1[];
extern const u8 gFileED1412Ac[];
extern const u8 gFileED1412Am[];
extern const u8 gFileED1541A[];
extern const u8 gFileED1541Ac[];
extern const u8 gFileED1541Am[];
extern const u8 gFileEV1403A[];
extern const u8 gFileEV1403Ac[];
extern const u8 gFileEV1403Am[];
extern const u8 gFileEV1404A[];
extern const u8 gFileEV1404Ac[];
extern const u8 gFileEV1404Am[];
extern const u8 gFileEW0004Ac[];
extern const u8 gFileEW0004Am[];
extern const u8 gFileED1611A[];
extern const u8 gFileED1611Ac[];
extern const u8 gFileED1611Am[];
extern const u8 gFileED1631A[];
extern const u8 gFileED1631Ac[];
extern const u8 gFileED1631Am[];
extern const u8 gFileED1711A[];
extern const u8 gFileED1711Ac[];
extern const u8 gFileED1711Am[];
extern const u8 gFileED1731A[];
extern const u8 gFileED1731Ac[];
extern const u8 gFileED1731Am[];
extern const u8 gFileED1732A[];
extern const u8 gFileED1732Ac[];
extern const u8 gFileED1732Am[];
extern const u8 gFileED1733A[];
extern const u8 gFileED1733Ac[];
extern const u8 gFileED1733Am[];
extern const u8 gFileED1734A[];
extern const u8 gFileED1734Ac[];
extern const u8 gFileED1734Am[];
extern const u8 gFileED1745A[];
extern const u8 gFileED1745Ac[];
extern const u8 gFileED1745Am[];
extern const u8 gFileEV1501A[];
extern const u8 gFileEV1501Ac[];
extern const u8 gFileEV1501Am[];
extern const u8 gFileEV1502A[];
extern const u8 gFileEV1502Ac[];
extern const u8 gFileEV1502Am[];
extern const u8 gFileEW0005Ac[];
extern const u8 gFileEW0005Am[];
extern const u8 gFileEP0103Ac[];
extern const u8 gFileEP0103Am[];
extern const u8 gFileET0101A1[];
extern const u8 gFileEH0199A1[];
extern const u8 gFileEX1703A[];
extern const u8 gFileEX1703Ac[];
extern const u8 gFileEX1703Am[];
extern const u8 gFileEX1602A[];
extern const u8 gFileEX1602A1[];
extern const u8 gFileEX1602Ac[];
extern const u8 gFileEX1602Am[];
extern const u8 gFileEV1702A[];
extern const u8 gFileEV1702Ac[];
extern const u8 gFileEV1702Am[];
extern const u8 gFileEP0501A[];
extern const u8 gFileEP0501Ac[];
extern const u8 gFileEP0501Am[];
extern const u8 gFileEP0502A[];
extern const u8 gFileEP0502Ac[];
extern const u8 gFileEP0502Am[];
extern const u8 gFileEP0503A[];
extern const u8 gFileEP0503Ac[];
extern const u8 gFileEP0503Am[];
extern const u8 gFileEP0504A[];
extern const u8 gFileEP0504Ac[];
extern const u8 gFileEP0504Am[];
extern const u8 gFileED1811A[];
extern const u8 gFileED1811Ac[];
extern const u8 gFileED1811Am[];
extern const u8 gFileEP0502A2m[];
extern const u8 gFileED1911A[];
extern const u8 gFileED1911Ac[];
extern const u8 gFileED1911Am[];
extern const u8 gFileED2011A[];
extern const u8 gFileED2011Ac[];
extern const u8 gFileED2011Am[];
extern const u8 gFileED2121A[];
extern const u8 gFileED2121Ac[];
extern const u8 gFileED2121Am[];
extern const u8 gFileED2141A[];
extern const u8 gFileED2141Ac[];
extern const u8 gFileED2141Am[];
extern const u8 gFileEP0601A[];
extern const u8 gFileEP0601Ac[];
extern const u8 gFileEP0601Am[];
extern const u8 gFileEP0701A[];
extern const u8 gFileEP0701Ac[];
extern const u8 gFileEP0701Am[];
extern const u8 gFileED2211A[];
extern const u8 gFileED2211Ac[];
extern const u8 gFileED2211Am[];
extern const u8 gFileEP0801A[];
extern const u8 gFileEP0801Ac[];
extern const u8 gFileEP0801Am[];
extern const u8 gFileED2311A[];
extern const u8 gFileED2311Ac[];
extern const u8 gFileED2311Am[];
extern const u8 gFileEP0901A[];
extern const u8 gFileEP0901Ac[];
extern const u8 gFileEP0901Am[];
extern const u8 gFileEV1901A[];
extern const u8 gFileEV1901Ac[];
extern const u8 gFileEV1901Am[];
extern const u8 gFileEV1902A[];
extern const u8 gFileEV1902Ac[];
extern const u8 gFileEV1902Am[];
extern const u8 gFileEV1903A[];
extern const u8 gFileEV1903Ac[];
extern const u8 gFileEV1903Am[];
extern const u8 gFileEV1904A[];
extern const u8 gFileEV1904Ac[];
extern const u8 gFileEV1904Am[];
extern const u8 gFileEV1905A[];
extern const u8 gFileEV1905Ac[];
extern const u8 gFileEV1905Am[];
extern const u8 gFileEV1906A[];
extern const u8 gFileEV1906Ac[];
extern const u8 gFileEV1906Am[];
extern const u8 gFileED2411A[];
extern const u8 gFileED2411Ac[];
extern const u8 gFileED2411Am[];
extern const u8 gFileED2431B[];
extern const u8 gFileED2431Bc[];
extern const u8 gFileED2431Bm[];
extern const u8 gFileEH0199D[];
extern const u8 gFileEH0199D1[];
extern const u8 gFileEH0199Dc[];
extern const u8 gFileEH0199Dm[];
extern const u8 gFileEH0199E[];
extern const u8 gFileEH0299A[];
extern const u8 gFileEH0299A1[];
extern const u8 gFileEH0299Ac[];
extern const u8 gFileEH0299Am[];
extern const u8 gFileEH0299C[];
extern const u8 gFileEH0299C1[];
extern const u8 gFileEH0299Cc[];
extern const u8 gFileEH0299Cm[];
extern const u8 gFileEP2601A[];
extern const u8 gFileEP2601Ac[];
extern const u8 gFileEP2601Am[];
extern const u8 gFileEV0103A[];
extern const u8 gFileEV0103Ac[];
extern const u8 gFileEV0103Am[];
extern const u8 gFileEV0206A[];
extern const u8 gFileEV0206Ac[];
extern const u8 gFileEV0206Am[];
extern const u8 gFileEV0306B[];
extern const u8 gFileEV0306Bc[];
extern const u8 gFileEV0306Bm[];
extern const u8 gFileEV2101A[];
extern const u8 gFileEV2101Ac[];
extern const u8 gFileEV2101Am[];
extern const u8 gFileEV2102A[];
extern const u8 gFileEV2102Ac[];
extern const u8 gFileEV2102Am[];
extern const u8 gFileEV2102B[];
extern const u8 gFileEV2203A[];
extern const u8 gFileEV2203Ac[];
extern const u8 gFileEV2203Am[];
extern const u8 gFileEP1001A[];
extern const u8 gFileEP1001A1[];
extern const u8 gFileEP1001Ac[];
extern const u8 gFileEP1001Am[];
extern const u8 gFileEV2301A[];
extern const u8 gFileEV2301Ac[];
extern const u8 gFileEV2301Am[];
extern const u8 gFileEV2304A[];
extern const u8 gFileEV2304A1[];
extern const u8 gFileEV2304Ac[];
extern const u8 gFileEV2304Am[];
extern const u8 gFileED2511A[];
extern const u8 gFileED2511Ac[];
extern const u8 gFileED2511Am[];
extern const u8 gFileED2621A[];
extern const u8 gFileED2621Ac[];
extern const u8 gFileED2621Am[];
extern const u8 gFileED2631A[];
extern const u8 gFileED2631Ac[];
extern const u8 gFileED2631Am[];
extern const u8 gFileED2643A[];
extern const u8 gFileED2643Ac[];
extern const u8 gFileED2643Am[];
extern const u8 gFileEP1101A[];
extern const u8 gFileEP1101A1[];
extern const u8 gFileEP1101Ac[];
extern const u8 gFileEP1101Am[];
extern const u8 gFileED1221A[];
extern const u8 gFileED1221Ac[];
extern const u8 gFileED1221Am[];
extern const u8 gFileED1521A[];
extern const u8 gFileED1521Ac[];
extern const u8 gFileED1521Am[];
extern const u8 gFileEV2401A[];
extern const u8 gFileEV2401A1[];
extern const u8 gFileEV2401Ac[];
extern const u8 gFileEV2401Am[];
extern const u8 gFileEV2402A[];
extern const u8 gFileEV2402A1[];
extern const u8 gFileEV2402Ac[];
extern const u8 gFileEV2402Am[];
extern const u8 gFileEV2403A[];
extern const u8 gFileEV2403Ac[];
extern const u8 gFileEV2403Am[];
extern const u8 gFileEV2404A[];
extern const u8 gFileEV2404Ac[];
extern const u8 gFileEV2404Am[];
extern const u8 gFileEV2405A[];
extern const u8 gFileEV2405Ac[];
extern const u8 gFileEV2405Am[];
extern const u8 gFileEV2406A[];
extern const u8 gFileEV2406Ac[];
extern const u8 gFileEV2406Am[];
extern const u8 gFileEV2409A[];
extern const u8 gFileEV2409A1[];
extern const u8 gFileEV2409Ac[];
extern const u8 gFileEV2409Am[];
extern const u8 gFileED2711A[];
extern const u8 gFileED2711A1[];
extern const u8 gFileED2711Ac[];
extern const u8 gFileED2711Am[];
extern const u8 gFileED2821A[];
extern const u8 gFileED2821Ac[];
extern const u8 gFileED2821Am[];
extern const u8 gFileED2831A[];
extern const u8 gFileED2831Ac[];
extern const u8 gFileED2831Am[];
extern const u8 gFileED2832A[];
extern const u8 gFileED2832Ac[];
extern const u8 gFileED2832Am[];
extern const u8 gFileED2833A[];
extern const u8 gFileED2833Ac[];
extern const u8 gFileED2833Am[];
extern const u8 gFileED2844A[];
extern const u8 gFileED2844Ac[];
extern const u8 gFileED2844Am[];
extern const u8 gFileED2911A[];
extern const u8 gFileED2911Ac[];
extern const u8 gFileED2911Am[];
extern const u8 gFileED3021A[];
extern const u8 gFileED3021Ac[];
extern const u8 gFileED3021Am[];
extern const u8 gFileED3041A[];
extern const u8 gFileED3041Ac[];
extern const u8 gFileED3041Am[];
extern const u8 gFileEP1201A[];
extern const u8 gFileEP1201Ac[];
extern const u8 gFileEP1201Am[];
extern const u8 gFileEP1202A[];
extern const u8 gFileEP1202Ac[];
extern const u8 gFileEP1202Am[];
extern const u8 gFileEP1301A[];
extern const u8 gFileEP1301Ac[];
extern const u8 gFileEP1301Am[];
extern const u8 gFileED3032A[];
extern const u8 gFileED3032Ac[];
extern const u8 gFileED3032Am[];
extern const u8 gFileED3033A[];
extern const u8 gFileED3033Ac[];
extern const u8 gFileED3033Am[];
extern const u8 gFileEV2602A[];
extern const u8 gFileEV2602Ac[];
extern const u8 gFileEV2602Am[];
extern const u8 gFileEV2603A[];
extern const u8 gFileEV2603Ac[];
extern const u8 gFileEV2603Am[];
extern const u8 gFileEV2605A[];
extern const u8 gFileEV2605Ac[];
extern const u8 gFileEV2605Am[];
extern const u8 gFileEV2607A[];
extern const u8 gFileEV2607Ac[];
extern const u8 gFileEV2607Am[];
extern const u8 gFileEV2609A[];
extern const u8 gFileEV2609A1[];
extern const u8 gFileEV2609Ac[];
extern const u8 gFileEV2609Am[];
extern const u8 gFileEV2611A[];
extern const u8 gFileEV2611Ac[];
extern const u8 gFileEV2611Am[];
extern const u8 gFileEV2610A[];
extern const u8 gFileEV2610Ac[];
extern const u8 gFileEV2610Am[];
extern const u8 gFileED3111A[];
extern const u8 gFileED3111Ac[];
extern const u8 gFileED3111Am[];
extern const u8 gFileED3131A[];
extern const u8 gFileED3131Ac[];
extern const u8 gFileED3131Am[];
extern const u8 gFileED3141A[];
extern const u8 gFileED3141Ac[];
extern const u8 gFileED3141Am[];
extern const u8 gFileEP1401A[];
extern const u8 gFileEP1401A1[];
extern const u8 gFileEP1401Ac[];
extern const u8 gFileEP1401Am[];
extern const u8 gFileEP1402Am[];
extern const u8 gFileEV3701A[];
extern const u8 gFileEV3701Ac[];
extern const u8 gFileEV3701Am[];
extern const u8 gFileEV3702A[];
extern const u8 gFileEV3702Ac[];
extern const u8 gFileEV3702Am[];
extern const u8 gFileEV3703A[];
extern const u8 gFileEV3703Ac[];
extern const u8 gFileEV3703Am[];
extern const u8 gFileED7311A[];
extern const u8 gFileED7311A1[];
extern const u8 gFileED7311Ac[];
extern const u8 gFileED7311Am[];
extern const u8 gFileED7321A[];
extern const u8 gFileED7321Ac[];
extern const u8 gFileED7321Am[];
extern const u8 gFileED7322A[];
extern const u8 gFileED7322Ac[];
extern const u8 gFileED7322Am[];
extern const u8 gFileED7323A[];
extern const u8 gFileED7323Ac[];
extern const u8 gFileED7323Am[];
extern const u8 gFileED7324Am[];
extern const u8 gFileED7325Am[];
extern const u8 gFileED7326A[];
extern const u8 gFileED7326Ac[];
extern const u8 gFileED7326Am[];
extern const u8 gFileED7327A[];
extern const u8 gFileED7327Ac[];
extern const u8 gFileED7327Am[];
extern const u8 gFileED7328A[];
extern const u8 gFileED7328A1[];
extern const u8 gFileED7328Ac[];
extern const u8 gFileED7328Am[];
extern const u8 gFileED7329A[];
extern const u8 gFileED7329Ac[];
extern const u8 gFileED7329Am[];
extern const u8 gFileED7331A[];
extern const u8 gFileED7331A1[];
extern const u8 gFileED7331Ac[];
extern const u8 gFileED7331Am[];
extern const u8 gFileED7341A[];
extern const u8 gFileED7341Ac[];
extern const u8 gFileED7341Am[];
extern const u8 gFileEHAZE1A[];
extern const u8 gFileEHAZE1Ac[];
extern const u8 gFileEHAZE1Am[];
extern const u8 gFileED7911A[];
extern const u8 gFileED7911Ac[];
extern const u8 gFileED7911Am[];
extern const u8 gFileED7941A[];
extern const u8 gFileED7941Ac[];
extern const u8 gFileED7941Am[];
extern const u8 gFileEW0006Ac[];
extern const u8 gFileEW0006Am[];
extern const u8 gFileEW0007Ac[];
extern const u8 gFileEW0007Am[];
extern const u8 gFileEW0008Ac[];
extern const u8 gFileEW0008Am[];
extern const u8 gFileED7921Am[];
extern const u8 gFileED7951A[];
extern const u8 gFileED7951Ac[];
extern const u8 gFileED7951Am[];
extern const u8 gFileED7961A[];
extern const u8 gFileED7961Ac[];
extern const u8 gFileED7961Am[];
extern const u8 gFileED7971Am[];
extern const u8 gFileEV0904A1[];
extern const u8 gFileED3211A[];
extern const u8 gFileED3211Ac[];
extern const u8 gFileED3211Am[];
extern const u8 gFileED3212A[];
extern const u8 gFileED3213A[];
extern const u8 gFileED3213Ac[];
extern const u8 gFileED3213Am[];
extern const u8 gFileED3214A[];
extern const u8 gFileED3214Ac[];
extern const u8 gFileED3214Am[];
extern const u8 gFileED3231Am[];
extern const u8 gFileED3232Am[];
extern const u8 gFileED3233Am[];
extern const u8 gFileED3244A[];
extern const u8 gFileED3244Ac[];
extern const u8 gFileED3244Am[];
#endif

const File gGroundFiles[GROUND_FILES_COUNT] = {
#ifdef SKY_STORY
    [0] = { "A01P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [0] = { "A01P01", &gFileA01P01, },
#endif
    [1] = { "A01P01c", &gFileA01P01c, },
    [2] = { "A01P01m", &gFileA01P01m, },
#ifdef SKY_STORY
    [3] = { "A01P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [3] = { "A01P02", &gFileA01P02, },
#endif
#ifdef SKY_STORY
    [4] = { "A02P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [4] = { "A02P01", &gFileA02P01, },
#endif
#ifdef SKY_STORY
    [5] = { "A02P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [5] = { "A02P01c", &gFileA02P01c, },
#endif
#ifdef SKY_STORY
    [6] = { "A02P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [6] = { "A02P01m", &gFileA02P01m, },
#endif
#ifdef SKY_STORY
    [7] = { "A02P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [7] = { "A02P02", &gFileA02P02, },
#endif
#ifdef SKY_STORY
    [8] = { "A02P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [8] = { "A02P02c", &gFileA02P02c, },
#endif
#ifdef SKY_STORY
    [9] = { "A02P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [9] = { "A02P02m", &gFileA02P02m, },
#endif
#ifdef SKY_STORY
    [10] = { "A02P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [10] = { "A02P03", &gFileA02P03, },
#endif
#ifdef SKY_STORY
    [11] = { "A02P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [11] = { "A02P03c", &gFileA02P03c, },
#endif
#ifdef SKY_STORY
    [12] = { "A02P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [12] = { "A02P03m", &gFileA02P03m, },
#endif
#ifdef SKY_STORY
    [13] = { "A02P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [13] = { "A02P04", &gFileA02P04, },
#endif
#ifdef SKY_STORY
    [14] = { "A02P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [14] = { "A02P04c", &gFileA02P04c, },
#endif
#ifdef SKY_STORY
    [15] = { "A02P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [15] = { "A02P04m", &gFileA02P04m, },
#endif
#ifdef SKY_STORY
    [16] = { "A03P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [16] = { "A03P01", &gFileA03P01, },
#endif
#ifdef SKY_STORY
    [17] = { "A03P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [17] = { "A03P01c", &gFileA03P01c, },
#endif
#ifdef SKY_STORY
    [18] = { "A03P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [18] = { "A03P01m", &gFileA03P01m, },
#endif
#ifdef SKY_STORY
    [19] = { "A03P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [19] = { "A03P02", &gFileA03P02, },
#endif
#ifdef SKY_STORY
    [20] = { "A03P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [20] = { "A03P03", &gFileA03P03, },
#endif
#ifdef SKY_STORY
    [21] = { "A03P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [21] = { "A03P03c", &gFileA03P03c, },
#endif
#ifdef SKY_STORY
    [22] = { "A03P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [22] = { "A03P03m", &gFileA03P03m, },
#endif
#ifdef SKY_STORY
    [23] = { "A04P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [23] = { "A04P01", &gFileA04P01, },
#endif
#ifdef SKY_STORY
    [24] = { "A04P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [24] = { "A04P011", &gFileA04P011, },
#endif
#ifdef SKY_STORY
    [25] = { "A04P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [25] = { "A04P01c", &gFileA04P01c, },
#endif
#ifdef SKY_STORY
    [26] = { "A04P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [26] = { "A04P01m", &gFileA04P01m, },
#endif
#ifdef SKY_STORY
    [27] = { "A04P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [27] = { "A04P02", &gFileA04P02, },
#endif
#ifdef SKY_STORY
    [28] = { "A04P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [28] = { "A04P02c", &gFileA04P02c, },
#endif
#ifdef SKY_STORY
    [29] = { "A04P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [29] = { "A04P02m", &gFileA04P02m, },
#endif
#ifdef SKY_STORY
    [30] = { "A04P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [30] = { "A04P03", &gFileA04P03, },
#endif
#ifdef SKY_STORY
    [31] = { "A04P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [31] = { "A04P03c", &gFileA04P03c, },
#endif
#ifdef SKY_STORY
    [32] = { "A04P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [32] = { "A04P03m", &gFileA04P03m, },
#endif
#ifdef SKY_STORY
    [33] = { "A04P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [33] = { "A04P04", &gFileA04P04, },
#endif
#ifdef SKY_STORY
    [34] = { "A04P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [34] = { "A04P04c", &gFileA04P04c, },
#endif
#ifdef SKY_STORY
    [35] = { "A04P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [35] = { "A04P04m", &gFileA04P04m, },
#endif
#ifdef SKY_STORY
    [36] = { "A05P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [36] = { "A05P01", &gFileA05P01, },
#endif
#ifdef SKY_STORY
    [37] = { "A05P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [37] = { "A05P011", &gFileA05P011, },
#endif
#ifdef SKY_STORY
    [38] = { "A05P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [38] = { "A05P01c", &gFileA05P01c, },
#endif
#ifdef SKY_STORY
    [39] = { "A05P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [39] = { "A05P01m", &gFileA05P01m, },
#endif
#ifdef SKY_STORY
    [40] = { "A05P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [40] = { "A05P02", &gFileA05P02, },
#endif
#ifdef SKY_STORY
    [41] = { "A05P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [41] = { "A05P02c", &gFileA05P02c, },
#endif
#ifdef SKY_STORY
    [42] = { "A05P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [42] = { "A05P02m", &gFileA05P02m, },
#endif
#ifdef SKY_STORY
    [43] = { "A05P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [43] = { "A05P03", &gFileA05P03, },
#endif
#ifdef SKY_STORY
    [44] = { "A05P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [44] = { "A05P03c", &gFileA05P03c, },
#endif
#ifdef SKY_STORY
    [45] = { "A05P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [45] = { "A05P03m", &gFileA05P03m, },
#endif
#ifdef SKY_STORY
    [46] = { "B01P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [46] = { "B01P01A", &gFileB01P01A, },
#endif
#ifdef SKY_STORY
    [47] = { "B01P01A1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [47] = { "B01P01A1", &gFileB01P01A1, },
#endif
#ifdef SKY_STORY
    [48] = { "B01P01Ac", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [48] = { "B01P01Ac", &gFileB01P01Ac, },
#endif
#ifdef SKY_STORY
    [49] = { "B01P01Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [49] = { "B01P01Am", &gFileB01P01Am, },
#endif
#ifdef SKY_STORY
    [50] = { "B01P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [50] = { "B01P01B", &gFileB01P01B, },
#endif
#ifdef SKY_STORY
    [51] = { "B01P01B1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [51] = { "B01P01B1", &gFileB01P01A1, }, /* alias: data/map_bg/B01P01B1.bpa */
#endif
#ifdef SKY_STORY
    [52] = { "B01P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [52] = { "B01P01B3", &gFileB01P01B3, },
#endif
#ifdef SKY_STORY
    [53] = { "B01P01Bc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [53] = { "B01P01Bc", &gFileB01P01Bc, },
#endif
#ifdef SKY_STORY
    [54] = { "B01P01Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [54] = { "B01P01Bm", &gFileB01P01Bm, },
#endif
#ifdef SKY_STORY
    [55] = { "B01P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [55] = { "B01P01C", &gFileB01P01C, },
#endif
#ifdef SKY_STORY
    [56] = { "B01P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [56] = { "B01P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B01P01C1.bpa */
#endif
#ifdef SKY_STORY
    [57] = { "B01P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [57] = { "B01P01Cc", &gFileB01P01Cc, },
#endif
#ifdef SKY_STORY
    [58] = { "B01P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [58] = { "B01P01Cm", &gFileB01P01Cm, },
#endif
#ifdef SKY_STORY
    [59] = { "B01P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [59] = { "B01P02A", &gFileB01P02A, },
#endif
#ifdef SKY_STORY
    [60] = { "B01P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [60] = { "B01P02Am", &gFileB01P02Am, },
#endif
#ifdef SKY_STORY
    [61] = { "B01P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [61] = { "B01P02B", &gFileB01P02A, }, /* alias: data/map_bg/B01P02B.bpl */
#endif
#ifdef SKY_STORY
    [62] = { "B01P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [62] = { "B01P02Bm", &gFileB01P02Bm, },
#endif
#ifdef SKY_STORY
    [63] = { "B01P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [63] = { "B01P02C", &gFileB01P02C, },
#endif
#ifdef SKY_STORY
    [64] = { "B01P02Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [64] = { "B01P02Cc", &gFileB01P02Cc, },
#endif
#ifdef SKY_STORY
    [65] = { "B01P02Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [65] = { "B01P02Cm", &gFileB01P02Cm, },
#endif
#ifdef SKY_STORY
    [66] = { "B01P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [66] = { "B01P02c", &gFileB01P02c, },
#endif
#ifdef SKY_STORY
    [67] = { "B02P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [67] = { "B02P01A", &gFileB01P01A, }, /* alias: data/map_bg/B02P01A.bpl */
#endif
#ifdef SKY_STORY
    [68] = { "B02P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [68] = { "B02P01B", &gFileB02P01B, },
#endif
#ifdef SKY_STORY
    [69] = { "B02P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [69] = { "B02P01B3", &gFileB02P01B3, },
#endif
#ifdef SKY_STORY
    [70] = { "B02P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [70] = { "B02P01C", &gFileB02P01C, },
#endif
#ifdef SKY_STORY
    [71] = { "B02P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [71] = { "B02P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B02P01C1.bpa */
#endif
#ifdef SKY_STORY
    [72] = { "B02P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [72] = { "B02P01Cc", &gFileB02P01Cc, },
#endif
#ifdef SKY_STORY
    [73] = { "B02P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [73] = { "B02P01Cm", &gFileB02P01Cm, },
#endif
#ifdef SKY_STORY
    [74] = { "B02P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [74] = { "B02P02A", &gFileB01P02A, }, /* alias: data/map_bg/B02P02A.bpl */
#endif
#ifdef SKY_STORY
    [75] = { "B02P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [75] = { "B02P02B", &gFileB01P02A, }, /* alias: data/map_bg/B02P02B.bpl */
#endif
#ifdef SKY_STORY
    [76] = { "B02P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [76] = { "B02P02C", &gFileB01P02C, }, /* alias: data/map_bg/B02P02C.bpl */
#endif
#ifdef SKY_STORY
    [77] = { "B03P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [77] = { "B03P01A", &gFileB01P01A, }, /* alias: data/map_bg/B03P01A.bpl */
#endif
#ifdef SKY_STORY
    [78] = { "B03P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [78] = { "B03P01B", &gFileB03P01B, },
#endif
#ifdef SKY_STORY
    [79] = { "B03P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [79] = { "B03P01B3", &gFileB03P01B3, },
#endif
#ifdef SKY_STORY
    [80] = { "B03P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [80] = { "B03P01C", &gFileB03P01C, },
#endif
#ifdef SKY_STORY
    [81] = { "B03P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [81] = { "B03P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B03P01C1.bpa */
#endif
#ifdef SKY_STORY
    [82] = { "B03P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [82] = { "B03P01Cc", &gFileB03P01Cc, },
#endif
#ifdef SKY_STORY
    [83] = { "B03P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [83] = { "B03P01Cm", &gFileB03P01Cm, },
#endif
#ifdef SKY_STORY
    [84] = { "B03P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [84] = { "B03P02A", &gFileB01P02A, }, /* alias: data/map_bg/B03P02A.bpl */
#endif
#ifdef SKY_STORY
    [85] = { "B03P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [85] = { "B03P02B", &gFileB01P02A, }, /* alias: data/map_bg/B03P02B.bpl */
#endif
#ifdef SKY_STORY
    [86] = { "B03P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [86] = { "B03P02C", &gFileB01P02C, }, /* alias: data/map_bg/B03P02C.bpl */
#endif
#ifdef SKY_STORY
    [87] = { "B04P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [87] = { "B04P01A", &gFileB01P01A, }, /* alias: data/map_bg/B04P01A.bpl */
#endif
#ifdef SKY_STORY
    [88] = { "B04P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [88] = { "B04P01B", &gFileB04P01B, },
#endif
#ifdef SKY_STORY
    [89] = { "B04P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [89] = { "B04P01B3", &gFileB04P01B3, },
#endif
#ifdef SKY_STORY
    [90] = { "B04P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [90] = { "B04P01C", &gFileB04P01C, },
#endif
#ifdef SKY_STORY
    [91] = { "B04P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [91] = { "B04P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B04P01C1.bpa */
#endif
#ifdef SKY_STORY
    [92] = { "B04P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [92] = { "B04P01Cc", &gFileB04P01Cc, },
#endif
#ifdef SKY_STORY
    [93] = { "B04P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [93] = { "B04P01Cm", &gFileB04P01Cm, },
#endif
#ifdef SKY_STORY
    [94] = { "B04P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [94] = { "B04P02A", &gFileB01P02A, }, /* alias: data/map_bg/B04P02A.bpl */
#endif
#ifdef SKY_STORY
    [95] = { "B04P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [95] = { "B04P02B", &gFileB01P02A, }, /* alias: data/map_bg/B04P02B.bpl */
#endif
#ifdef SKY_STORY
    [96] = { "B04P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [96] = { "B04P02C", &gFileB01P02C, }, /* alias: data/map_bg/B04P02C.bpl */
#endif
#ifdef SKY_STORY
    [97] = { "B05P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [97] = { "B05P01A", &gFileB05P01A, },
#endif
#ifdef SKY_STORY
    [98] = { "B05P01A1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [98] = { "B05P01A1", &gFileB01P01A1, }, /* alias: data/map_bg/B05P01A1.bpa */
#endif
#ifdef SKY_STORY
    [99] = { "B05P01Ac", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [99] = { "B05P01Ac", &gFileB05P01Ac, },
#endif
#ifdef SKY_STORY
    [100] = { "B05P01Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [100] = { "B05P01Am", &gFileB05P01Am, },
#endif
#ifdef SKY_STORY
    [101] = { "B05P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [101] = { "B05P01B", &gFileB05P01B, },
#endif
#ifdef SKY_STORY
    [102] = { "B05P01B1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [102] = { "B05P01B1", &gFileB01P01A1, }, /* alias: data/map_bg/B05P01B1.bpa */
#endif
#ifdef SKY_STORY
    [103] = { "B05P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [103] = { "B05P01B3", &gFileB05P01B3, },
#endif
#ifdef SKY_STORY
    [104] = { "B05P01Bc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [104] = { "B05P01Bc", &gFileB05P01Bc, },
#endif
#ifdef SKY_STORY
    [105] = { "B05P01Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [105] = { "B05P01Bm", &gFileB05P01Bm, },
#endif
#ifdef SKY_STORY
    [106] = { "B05P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [106] = { "B05P01C", &gFileB05P01C, },
#endif
#ifdef SKY_STORY
    [107] = { "B05P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [107] = { "B05P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B05P01C1.bpa */
#endif
#ifdef SKY_STORY
    [108] = { "B05P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [108] = { "B05P01Cc", &gFileB05P01Cc, },
#endif
#ifdef SKY_STORY
    [109] = { "B05P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [109] = { "B05P01Cm", &gFileB05P01Cm, },
#endif
#ifdef SKY_STORY
    [110] = { "B05P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [110] = { "B05P02A", &gFileB05P02A, },
#endif
#ifdef SKY_STORY
    [111] = { "B05P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [111] = { "B05P02Am", &gFileB05P02Am, },
#endif
#ifdef SKY_STORY
    [112] = { "B05P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [112] = { "B05P02B", &gFileB05P02A, }, /* alias: data/map_bg/B05P02B.bpl */
#endif
#ifdef SKY_STORY
    [113] = { "B05P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [113] = { "B05P02Bm", &gFileB05P02Bm, },
#endif
#ifdef SKY_STORY
    [114] = { "B05P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [114] = { "B05P02C", &gFileB05P02C, },
#endif
#ifdef SKY_STORY
    [115] = { "B05P02Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [115] = { "B05P02Cc", &gFileB05P02Cc, },
#endif
#ifdef SKY_STORY
    [116] = { "B05P02Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [116] = { "B05P02Cm", &gFileB05P02Cm, },
#endif
#ifdef SKY_STORY
    [117] = { "B05P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [117] = { "B05P02c", &gFileB05P02c, },
#endif
#ifdef SKY_STORY
    [118] = { "B06P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [118] = { "B06P01A", &gFileB05P01A, }, /* alias: data/map_bg/B06P01A.bpl */
#endif
#ifdef SKY_STORY
    [119] = { "B06P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [119] = { "B06P01B", &gFileB06P01B, },
#endif
#ifdef SKY_STORY
    [120] = { "B06P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [120] = { "B06P01B3", &gFileB06P01B3, },
#endif
#ifdef SKY_STORY
    [121] = { "B06P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [121] = { "B06P01C", &gFileB06P01C, },
#endif
#ifdef SKY_STORY
    [122] = { "B06P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [122] = { "B06P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B06P01C1.bpa */
#endif
#ifdef SKY_STORY
    [123] = { "B06P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [123] = { "B06P01Cc", &gFileB06P01Cc, },
#endif
#ifdef SKY_STORY
    [124] = { "B06P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [124] = { "B06P01Cm", &gFileB05P01Cm, }, /* alias: data/map_bg_lz/B06P01Cm.bma.lz */
#endif
#ifdef SKY_STORY
    [125] = { "B06P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [125] = { "B06P02A", &gFileB05P02A, }, /* alias: data/map_bg/B06P02A.bpl */
#endif
#ifdef SKY_STORY
    [126] = { "B06P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [126] = { "B06P02B", &gFileB05P02A, }, /* alias: data/map_bg/B06P02B.bpl */
#endif
#ifdef SKY_STORY
    [127] = { "B06P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [127] = { "B06P02C", &gFileB05P02C, }, /* alias: data/map_bg/B06P02C.bpl */
#endif
#ifdef SKY_STORY
    [128] = { "B07P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [128] = { "B07P01A", &gFileB05P01A, }, /* alias: data/map_bg/B07P01A.bpl */
#endif
#ifdef SKY_STORY
    [129] = { "B07P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [129] = { "B07P01B", &gFileB07P01B, },
#endif
#ifdef SKY_STORY
    [130] = { "B07P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [130] = { "B07P01B3", &gFileB07P01B3, },
#endif
#ifdef SKY_STORY
    [131] = { "B07P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [131] = { "B07P01C", &gFileB07P01C, },
#endif
#ifdef SKY_STORY
    [132] = { "B07P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [132] = { "B07P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B07P01C1.bpa */
#endif
#ifdef SKY_STORY
    [133] = { "B07P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [133] = { "B07P01Cc", &gFileB07P01Cc, },
#endif
#ifdef SKY_STORY
    [134] = { "B07P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [134] = { "B07P01Cm", &gFileB07P01Cm, },
#endif
#ifdef SKY_STORY
    [135] = { "B07P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [135] = { "B07P02A", &gFileB05P02A, }, /* alias: data/map_bg/B07P02A.bpl */
#endif
#ifdef SKY_STORY
    [136] = { "B07P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [136] = { "B07P02B", &gFileB05P02A, }, /* alias: data/map_bg/B07P02B.bpl */
#endif
#ifdef SKY_STORY
    [137] = { "B07P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [137] = { "B07P02C", &gFileB05P02C, }, /* alias: data/map_bg/B07P02C.bpl */
#endif
#ifdef SKY_STORY
    [138] = { "B08P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [138] = { "B08P01A", &gFileB05P01A, }, /* alias: data/map_bg/B08P01A.bpl */
#endif
#ifdef SKY_STORY
    [139] = { "B08P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [139] = { "B08P01B", &gFileB08P01B, },
#endif
#ifdef SKY_STORY
    [140] = { "B08P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [140] = { "B08P01B3", &gFileB08P01B3, },
#endif
#ifdef SKY_STORY
    [141] = { "B08P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [141] = { "B08P01C", &gFileB08P01C, },
#endif
#ifdef SKY_STORY
    [142] = { "B08P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [142] = { "B08P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B08P01C1.bpa */
#endif
#ifdef SKY_STORY
    [143] = { "B08P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [143] = { "B08P01Cc", &gFileB08P01Cc, },
#endif
#ifdef SKY_STORY
    [144] = { "B08P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [144] = { "B08P01Cm", &gFileB07P01Cm, }, /* alias: data/map_bg_lz/B08P01Cm.bma.lz */
#endif
#ifdef SKY_STORY
    [145] = { "B08P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [145] = { "B08P02A", &gFileB05P02A, }, /* alias: data/map_bg/B08P02A.bpl */
#endif
#ifdef SKY_STORY
    [146] = { "B08P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [146] = { "B08P02B", &gFileB05P02A, }, /* alias: data/map_bg/B08P02B.bpl */
#endif
#ifdef SKY_STORY
    [147] = { "B08P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [147] = { "B08P02C", &gFileB05P02C, }, /* alias: data/map_bg/B08P02C.bpl */
#endif
#ifdef SKY_STORY
    [148] = { "B09P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [148] = { "B09P01A", &gFileB09P01A, },
#endif
#ifdef SKY_STORY
    [149] = { "B09P01A1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [149] = { "B09P01A1", &gFileB09P01A1, },
#endif
#ifdef SKY_STORY
    [150] = { "B09P01Ac", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [150] = { "B09P01Ac", &gFileB09P01Ac, },
#endif
#ifdef SKY_STORY
    [151] = { "B09P01Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [151] = { "B09P01Am", &gFileB09P01Am, },
#endif
#ifdef SKY_STORY
    [152] = { "B09P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [152] = { "B09P01B", &gFileB09P01B, },
#endif
#ifdef SKY_STORY
    [153] = { "B09P01B1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [153] = { "B09P01B1", &gFileB09P01B1, },
#endif
#ifdef SKY_STORY
    [154] = { "B09P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [154] = { "B09P01B3", &gFileB09P01B3, },
#endif
#ifdef SKY_STORY
    [155] = { "B09P01Bc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [155] = { "B09P01Bc", &gFileB09P01Bc, },
#endif
#ifdef SKY_STORY
    [156] = { "B09P01Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [156] = { "B09P01Bm", &gFileB09P01Bm, },
#endif
#ifdef SKY_STORY
    [157] = { "B09P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [157] = { "B09P01C", &gFileB09P01C, },
#endif
#ifdef SKY_STORY
    [158] = { "B09P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [158] = { "B09P01C1", &gFileB09P01C1, },
#endif
#ifdef SKY_STORY
    [159] = { "B09P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [159] = { "B09P01Cc", &gFileB09P01Cc, },
#endif
#ifdef SKY_STORY
    [160] = { "B09P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [160] = { "B09P01Cm", &gFileB09P01Cm, },
#endif
#ifdef SKY_STORY
    [161] = { "B09P021", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [161] = { "B09P021", &gFileB09P021, },
#endif
#ifdef SKY_STORY
    [162] = { "B09P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [162] = { "B09P02A", &gFileB09P02A, },
#endif
#ifdef SKY_STORY
    [163] = { "B09P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [163] = { "B09P02Am", &gFileB09P02Am, },
#endif
#ifdef SKY_STORY
    [164] = { "B09P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [164] = { "B09P02B", &gFileB09P02A, }, /* alias: data/map_bg/B09P02B.bpl */
#endif
#ifdef SKY_STORY
    [165] = { "B09P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [165] = { "B09P02Bm", &gFileB09P02Bm, },
#endif
#ifdef SKY_STORY
    [166] = { "B09P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [166] = { "B09P02C", &gFileB09P02C, },
#endif
#ifdef SKY_STORY
    [167] = { "B09P02C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [167] = { "B09P02C1", &gFileB09P02C1, },
#endif
#ifdef SKY_STORY
    [168] = { "B09P02Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [168] = { "B09P02Cc", &gFileB09P02Cc, },
#endif
#ifdef SKY_STORY
    [169] = { "B09P02Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [169] = { "B09P02Cm", &gFileB09P02Cm, },
#endif
#ifdef SKY_STORY
    [170] = { "B09P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [170] = { "B09P02c", &gFileB09P02c, },
#endif
#ifdef SKY_STORY
    [171] = { "B10P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [171] = { "B10P01A", &gFileB10P01A, },
#endif
#ifdef SKY_STORY
    [172] = { "B10P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [172] = { "B10P01B", &gFileB10P01B, },
#endif
#ifdef SKY_STORY
    [173] = { "B10P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [173] = { "B10P01B3", &gFileB10P01B3, },
#endif
#ifdef SKY_STORY
    [174] = { "B10P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [174] = { "B10P01C", &gFileB10P01C, },
#endif
#ifdef SKY_STORY
    [175] = { "B10P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [175] = { "B10P01C1", &gFileB09P01B1, }, /* alias: data/map_bg/B10P01C1.bpa */
#endif
#ifdef SKY_STORY
    [176] = { "B10P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [176] = { "B10P01Cc", &gFileB10P01Cc, },
#endif
#ifdef SKY_STORY
    [177] = { "B10P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [177] = { "B10P01Cm", &gFileB10P01Cm, },
#endif
#ifdef SKY_STORY
    [178] = { "B10P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [178] = { "B10P02A", &gFileB09P02A, }, /* alias: data/map_bg/B10P02A.bpl */
#endif
#ifdef SKY_STORY
    [179] = { "B10P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [179] = { "B10P02B", &gFileB09P02A, }, /* alias: data/map_bg/B10P02B.bpl */
#endif
#ifdef SKY_STORY
    [180] = { "B10P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [180] = { "B10P02C", &gFileB09P02C, }, /* alias: data/map_bg/B10P02C.bpl */
#endif
#ifdef SKY_STORY
    [181] = { "B11P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [181] = { "B11P01A", &gFileB10P01A, }, /* alias: data/map_bg/B11P01A.bpl */
#endif
#ifdef SKY_STORY
    [182] = { "B11P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [182] = { "B11P01B", &gFileB11P01B, },
#endif
#ifdef SKY_STORY
    [183] = { "B11P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [183] = { "B11P01B3", &gFileB11P01B3, },
#endif
#ifdef SKY_STORY
    [184] = { "B11P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [184] = { "B11P01C", &gFileB11P01C, },
#endif
#ifdef SKY_STORY
    [185] = { "B11P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [185] = { "B11P01C1", &gFileB11P01C1, },
#endif
#ifdef SKY_STORY
    [186] = { "B11P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [186] = { "B11P01Cc", &gFileB11P01Cc, },
#endif
#ifdef SKY_STORY
    [187] = { "B11P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [187] = { "B11P01Cm", &gFileB11P01Cm, },
#endif
#ifdef SKY_STORY
    [188] = { "B11P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [188] = { "B11P02A", &gFileB09P02A, }, /* alias: data/map_bg/B11P02A.bpl */
#endif
#ifdef SKY_STORY
    [189] = { "B11P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [189] = { "B11P02B", &gFileB09P02A, }, /* alias: data/map_bg/B11P02B.bpl */
#endif
#ifdef SKY_STORY
    [190] = { "B11P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [190] = { "B11P02C", &gFileB09P02C, }, /* alias: data/map_bg/B11P02C.bpl */
#endif
#ifdef SKY_STORY
    [191] = { "B12P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [191] = { "B12P01A", &gFileB12P01A, },
#endif
#ifdef SKY_STORY
    [192] = { "B12P01A1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [192] = { "B12P01A1", &gFileB01P01A1, }, /* alias: data/map_bg/B12P01A1.bpa */
#endif
#ifdef SKY_STORY
    [193] = { "B12P01Ac", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [193] = { "B12P01Ac", &gFileB12P01Ac, },
#endif
#ifdef SKY_STORY
    [194] = { "B12P01Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [194] = { "B12P01Am", &gFileB12P01Am, },
#endif
#ifdef SKY_STORY
    [195] = { "B12P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [195] = { "B12P01B", &gFileB12P01B, },
#endif
#ifdef SKY_STORY
    [196] = { "B12P01B1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [196] = { "B12P01B1", &gFileB01P01A1, }, /* alias: data/map_bg/B12P01B1.bpa */
#endif
#ifdef SKY_STORY
    [197] = { "B12P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [197] = { "B12P01B3", &gFileB12P01B3, },
#endif
#ifdef SKY_STORY
    [198] = { "B12P01Bc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [198] = { "B12P01Bc", &gFileB12P01Bc, },
#endif
#ifdef SKY_STORY
    [199] = { "B12P01Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [199] = { "B12P01Bm", &gFileB12P01Bm, },
#endif
#ifdef SKY_STORY
    [200] = { "B12P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [200] = { "B12P01C", &gFileB12P01C, },
#endif
#ifdef SKY_STORY
    [201] = { "B12P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [201] = { "B12P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B12P01C1.bpa */
#endif
#ifdef SKY_STORY
    [202] = { "B12P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [202] = { "B12P01Cc", &gFileB12P01Cc, },
#endif
#ifdef SKY_STORY
    [203] = { "B12P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [203] = { "B12P01Cm", &gFileB12P01Cm, },
#endif
#ifdef SKY_STORY
    [204] = { "B12P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [204] = { "B12P02A", &gFileB12P02A, },
#endif
#ifdef SKY_STORY
    [205] = { "B12P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [205] = { "B12P02Am", &gFileB12P02Am, },
#endif
#ifdef SKY_STORY
    [206] = { "B12P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [206] = { "B12P02B", &gFileB12P02A, }, /* alias: data/map_bg/B12P02B.bpl */
#endif
#ifdef SKY_STORY
    [207] = { "B12P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [207] = { "B12P02Bm", &gFileB12P02Bm, },
#endif
#ifdef SKY_STORY
    [208] = { "B12P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [208] = { "B12P02C", &gFileB12P02C, },
#endif
#ifdef SKY_STORY
    [209] = { "B12P02Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [209] = { "B12P02Cc", &gFileB12P02Cc, },
#endif
#ifdef SKY_STORY
    [210] = { "B12P02Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [210] = { "B12P02Cm", &gFileB12P02Cm, },
#endif
#ifdef SKY_STORY
    [211] = { "B12P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [211] = { "B12P02c", &gFileB12P02c, },
#endif
#ifdef SKY_STORY
    [212] = { "B13P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [212] = { "B13P01A", &gFileB12P01A, }, /* alias: data/map_bg/B13P01A.bpl */
#endif
#ifdef SKY_STORY
    [213] = { "B13P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [213] = { "B13P01B", &gFileB13P01B, },
#endif
#ifdef SKY_STORY
    [214] = { "B13P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [214] = { "B13P01B3", &gFileB13P01B3, },
#endif
#ifdef SKY_STORY
    [215] = { "B13P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [215] = { "B13P01C", &gFileB13P01C, },
#endif
#ifdef SKY_STORY
    [216] = { "B13P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [216] = { "B13P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B13P01C1.bpa */
#endif
#ifdef SKY_STORY
    [217] = { "B13P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [217] = { "B13P01Cc", &gFileB13P01Cc, },
#endif
#ifdef SKY_STORY
    [218] = { "B13P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [218] = { "B13P01Cm", &gFileB13P01Cm, },
#endif
#ifdef SKY_STORY
    [219] = { "B13P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [219] = { "B13P02A", &gFileB12P02A, }, /* alias: data/map_bg/B13P02A.bpl */
#endif
#ifdef SKY_STORY
    [220] = { "B13P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [220] = { "B13P02B", &gFileB12P02A, }, /* alias: data/map_bg/B13P02B.bpl */
#endif
#ifdef SKY_STORY
    [221] = { "B13P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [221] = { "B13P02C", &gFileB12P02C, }, /* alias: data/map_bg/B13P02C.bpl */
#endif
#ifdef SKY_STORY
    [222] = { "B14P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [222] = { "B14P01A", &gFileB14P01A, },
#endif
#ifdef SKY_STORY
    [223] = { "B14P01A1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [223] = { "B14P01A1", &gFileB01P01A1, }, /* alias: data/map_bg/B14P01A1.bpa */
#endif
#ifdef SKY_STORY
    [224] = { "B14P01Ac", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [224] = { "B14P01Ac", &gFileB14P01Ac, },
#endif
#ifdef SKY_STORY
    [225] = { "B14P01Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [225] = { "B14P01Am", &gFileB14P01Am, },
#endif
#ifdef SKY_STORY
    [226] = { "B14P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [226] = { "B14P01B", &gFileB14P01B, },
#endif
#ifdef SKY_STORY
    [227] = { "B14P01B1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [227] = { "B14P01B1", &gFileB01P01A1, }, /* alias: data/map_bg/B14P01B1.bpa */
#endif
#ifdef SKY_STORY
    [228] = { "B14P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [228] = { "B14P01B3", &gFileB14P01B3, },
#endif
#ifdef SKY_STORY
    [229] = { "B14P01Bc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [229] = { "B14P01Bc", &gFileB14P01Bc, },
#endif
#ifdef SKY_STORY
    [230] = { "B14P01Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [230] = { "B14P01Bm", &gFileB14P01Bm, },
#endif
#ifdef SKY_STORY
    [231] = { "B14P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [231] = { "B14P01C", &gFileB14P01C, },
#endif
#ifdef SKY_STORY
    [232] = { "B14P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [232] = { "B14P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B14P01C1.bpa */
#endif
#ifdef SKY_STORY
    [233] = { "B14P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [233] = { "B14P01Cc", &gFileB14P01Cc, },
#endif
#ifdef SKY_STORY
    [234] = { "B14P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [234] = { "B14P01Cm", &gFileB14P01Cm, },
#endif
#ifdef SKY_STORY
    [235] = { "B14P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [235] = { "B14P02A", &gFileB14P02A, },
#endif
#ifdef SKY_STORY
    [236] = { "B14P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [236] = { "B14P02Am", &gFileB14P02Am, },
#endif
#ifdef SKY_STORY
    [237] = { "B14P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [237] = { "B14P02B", &gFileB14P02A, }, /* alias: data/map_bg/B14P02B.bpl */
#endif
#ifdef SKY_STORY
    [238] = { "B14P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [238] = { "B14P02Bm", &gFileB14P02Bm, },
#endif
#ifdef SKY_STORY
    [239] = { "B14P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [239] = { "B14P02C", &gFileB14P02C, },
#endif
#ifdef SKY_STORY
    [240] = { "B14P02Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [240] = { "B14P02Cc", &gFileB14P02Cc, },
#endif
#ifdef SKY_STORY
    [241] = { "B14P02Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [241] = { "B14P02Cm", &gFileB14P02Cm, },
#endif
#ifdef SKY_STORY
    [242] = { "B14P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [242] = { "B14P02c", &gFileB14P02c, },
#endif
#ifdef SKY_STORY
    [243] = { "B15P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [243] = { "B15P01A", &gFileB14P01A, }, /* alias: data/map_bg/B15P01A.bpl */
#endif
#ifdef SKY_STORY
    [244] = { "B15P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [244] = { "B15P01B", &gFileB15P01B, },
#endif
#ifdef SKY_STORY
    [245] = { "B15P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [245] = { "B15P01B3", &gFileB15P01B3, },
#endif
#ifdef SKY_STORY
    [246] = { "B15P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [246] = { "B15P01C", &gFileB15P01C, },
#endif
#ifdef SKY_STORY
    [247] = { "B15P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [247] = { "B15P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B15P01C1.bpa */
#endif
#ifdef SKY_STORY
    [248] = { "B15P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [248] = { "B15P01Cc", &gFileB15P01Cc, },
#endif
#ifdef SKY_STORY
    [249] = { "B15P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [249] = { "B15P01Cm", &gFileB15P01Cm, },
#endif
#ifdef SKY_STORY
    [250] = { "B15P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [250] = { "B15P02A", &gFileB14P02A, }, /* alias: data/map_bg/B15P02A.bpl */
#endif
#ifdef SKY_STORY
    [251] = { "B15P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [251] = { "B15P02B", &gFileB14P02A, }, /* alias: data/map_bg/B15P02B.bpl */
#endif
#ifdef SKY_STORY
    [252] = { "B15P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [252] = { "B15P02C", &gFileB14P02C, }, /* alias: data/map_bg/B15P02C.bpl */
#endif
#ifdef SKY_STORY
    [253] = { "B16P01A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [253] = { "B16P01A", &gFileB14P01A, }, /* alias: data/map_bg/B16P01A.bpl */
#endif
#ifdef SKY_STORY
    [254] = { "B16P01B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [254] = { "B16P01B", &gFileB16P01B, },
#endif
#ifdef SKY_STORY
    [255] = { "B16P01B3", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [255] = { "B16P01B3", &gFileB16P01B3, },
#endif
#ifdef SKY_STORY
    [256] = { "B16P01C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [256] = { "B16P01C", &gFileB16P01C, },
#endif
#ifdef SKY_STORY
    [257] = { "B16P01C1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [257] = { "B16P01C1", &gFileB01P01A1, }, /* alias: data/map_bg/B16P01C1.bpa */
#endif
#ifdef SKY_STORY
    [258] = { "B16P01Cc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [258] = { "B16P01Cc", &gFileB16P01Cc, },
#endif
#ifdef SKY_STORY
    [259] = { "B16P01Cm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [259] = { "B16P01Cm", &gFileB16P01Cm, },
#endif
#ifdef SKY_STORY
    [260] = { "B16P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [260] = { "B16P02A", &gFileB14P02A, }, /* alias: data/map_bg/B16P02A.bpl */
#endif
#ifdef SKY_STORY
    [261] = { "B16P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [261] = { "B16P02B", &gFileB14P02A, }, /* alias: data/map_bg/B16P02B.bpl */
#endif
#ifdef SKY_STORY
    [262] = { "B16P02C", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [262] = { "B16P02C", &gFileB14P02C, }, /* alias: data/map_bg/B16P02C.bpl */
#endif
    [263] = { "D01P01", &gFileD01P01, },
    [264] = { "D01P01c", &gFileD01P01c, },
    [265] = { "D01P01m", &gFileD01P01m, },
    [266] = { "D01P02", &gFileD01P02, },
    [267] = { "D01P02c", &gFileD01P02c, },
    [268] = { "D01P02m", &gFileD01P02m, },
#ifdef SKY_STORY
    [269] = { "D02P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [269] = { "D02P01", &gFileD02P01, },
#endif
#ifdef SKY_STORY
    [270] = { "D02P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [270] = { "D02P01c", &gFileD02P01c, },
#endif
#ifdef SKY_STORY
    [271] = { "D02P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [271] = { "D02P01m", &gFileD02P01m, },
#endif
    [272] = { "D02P02", &gFileD01P02, }, /* alias: data/map_bg/D02P02.bpl */
    [273] = { "D02P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D02P02c.bpc.lz */
#ifdef SKY_STORY
    [274] = { "D02P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [274] = { "D02P02m", &gFileD02P02m, },
#endif
#ifdef SKY_STORY
    [275] = { "D03P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [275] = { "D03P01", &gFileD03P01, },
#endif
#ifdef SKY_STORY
    [276] = { "D03P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [276] = { "D03P01c", &gFileD03P01c, },
#endif
#ifdef SKY_STORY
    [277] = { "D03P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [277] = { "D03P01m", &gFileD03P01m, },
#endif
#ifdef SKY_STORY
    [278] = { "D03P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [278] = { "D03P02", &gFileD03P02, },
#endif
#ifdef SKY_STORY
    [279] = { "D03P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [279] = { "D03P02c", &gFileD03P02c, },
#endif
#ifdef SKY_STORY
    [280] = { "D03P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [280] = { "D03P02m", &gFileD03P02m, },
#endif
#ifdef SKY_STORY
    [281] = { "D04P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [281] = { "D04P01", &gFileD04P01, },
#endif
#ifdef SKY_STORY
    [282] = { "D04P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [282] = { "D04P01c", &gFileD04P01c, },
#endif
#ifdef SKY_STORY
    [283] = { "D04P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [283] = { "D04P01m", &gFileD04P01m, },
#endif
#ifdef SKY_STORY
    [284] = { "D04P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [284] = { "D04P02", &gFileD04P02, },
#endif
#ifdef SKY_STORY
    [285] = { "D04P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [285] = { "D04P02c", &gFileD04P02c, },
#endif
#ifdef SKY_STORY
    [286] = { "D04P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [286] = { "D04P02m", &gFileD04P02m, },
#endif
#ifdef SKY_STORY
    [287] = { "D05P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [287] = { "D05P01", &gFileD05P01, },
#endif
#ifdef SKY_STORY
    [288] = { "D05P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [288] = { "D05P01c", &gFileD05P01c, },
#endif
#ifdef SKY_STORY
    [289] = { "D05P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [289] = { "D05P01m", &gFileD05P01m, },
#endif
    [290] = { "D05P02", &gFileD01P02, }, /* alias: data/map_bg/D05P02.bpl */
    [291] = { "D05P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D05P02c.bpc.lz */
#ifdef SKY_STORY
    [292] = { "D05P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [292] = { "D05P02m", &gFileD05P02m, },
#endif
#ifdef SKY_STORY
    [293] = { "D06P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [293] = { "D06P01", &gFileD06P01, },
#endif
#ifdef SKY_STORY
    [294] = { "D06P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [294] = { "D06P01c", &gFileD06P01c, },
#endif
#ifdef SKY_STORY
    [295] = { "D06P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [295] = { "D06P01m", &gFileD06P01m, },
#endif
    [296] = { "D06P02", &gFileD01P02, }, /* alias: data/map_bg/D06P02.bpl */
    [297] = { "D06P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D06P02c.bpc.lz */
#ifdef SKY_STORY
    [298] = { "D06P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [298] = { "D06P02m", &gFileD06P02m, },
#endif
#ifdef SKY_STORY
    [299] = { "D06P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [299] = { "D06P03", &gFileD06P03, },
#endif
#ifdef SKY_STORY
    [300] = { "D06P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [300] = { "D06P03c", &gFileD06P03c, },
#endif
#ifdef SKY_STORY
    [301] = { "D06P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [301] = { "D06P03m", &gFileD06P03m, },
#endif
#ifdef SKY_STORY
    [302] = { "D07P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [302] = { "D07P01", &gFileD07P01, },
#endif
#ifdef SKY_STORY
    [303] = { "D07P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [303] = { "D07P01c", &gFileD07P01c, },
#endif
#ifdef SKY_STORY
    [304] = { "D07P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [304] = { "D07P01m", &gFileD07P01m, },
#endif
#ifdef SKY_STORY
    [305] = { "D07P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [305] = { "D07P02", &gFileA04P01, }, /* alias: data/map_bg/D07P02.bpl */
#endif
#ifdef SKY_STORY
    [306] = { "D08P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [306] = { "D08P01", &gFileD08P01, },
#endif
#ifdef SKY_STORY
    [307] = { "D08P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [307] = { "D08P01c", &gFileD08P01c, },
#endif
#ifdef SKY_STORY
    [308] = { "D08P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [308] = { "D08P01m", &gFileD08P01m, },
#endif
#ifdef SKY_STORY
    [309] = { "D08P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [309] = { "D08P02", &gFileA02P03, }, /* alias: data/map_bg/D08P02.bpl */
#endif
#ifdef SKY_STORY
    [310] = { "D08P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [310] = { "D08P02c", &gFileA02P03c, }, /* alias: data/map_bg_lz/D08P02c.bpc.lz */
#endif
#ifdef SKY_STORY
    [311] = { "D08P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [311] = { "D08P02m", &gFileA02P03m, }, /* alias: data/map_bg_lz/D08P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [312] = { "D09P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [312] = { "D09P01", &gFileD09P01, },
#endif
#ifdef SKY_STORY
    [313] = { "D09P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [313] = { "D09P01c", &gFileD09P01c, },
#endif
#ifdef SKY_STORY
    [314] = { "D09P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [314] = { "D09P01m", &gFileD09P01m, },
#endif
    [315] = { "D09P02", &gFileD01P02, }, /* alias: data/map_bg/D09P02.bpl */
    [316] = { "D09P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D09P02c.bpc.lz */
#ifdef SKY_STORY
    [317] = { "D09P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [317] = { "D09P02m", &gFileD06P02m, }, /* alias: data/map_bg_lz/D09P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [318] = { "D09P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [318] = { "D09P03", &gFileD09P03, },
#endif
#ifdef SKY_STORY
    [319] = { "D09P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [319] = { "D09P03c", &gFileD09P03c, },
#endif
#ifdef SKY_STORY
    [320] = { "D09P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [320] = { "D09P03m", &gFileD09P03m, },
#endif
#ifdef SKY_STORY
    [321] = { "D10P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [321] = { "D10P01", &gFileA03P02, }, /* alias: data/map_bg/D10P01.bpl */
#endif
#ifdef SKY_STORY
    [322] = { "D10P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [322] = { "D10P01c", &gFileD10P01c, },
#endif
#ifdef SKY_STORY
    [323] = { "D10P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [323] = { "D10P01m", &gFileD10P01m, },
#endif
    [324] = { "D10P02", &gFileD01P02, }, /* alias: data/map_bg/D10P02.bpl */
    [325] = { "D10P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D10P02c.bpc.lz */
#ifdef SKY_STORY
    [326] = { "D10P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [326] = { "D10P02m", &gFileD06P02m, }, /* alias: data/map_bg_lz/D10P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [327] = { "D10P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [327] = { "D10P03", &gFileD10P03, },
#endif
#ifdef SKY_STORY
    [328] = { "D10P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [328] = { "D10P03c", &gFileD10P03c, },
#endif
#ifdef SKY_STORY
    [329] = { "D10P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [329] = { "D10P03m", &gFileD10P03m, },
#endif
#ifdef SKY_STORY
    [330] = { "D11P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [330] = { "D11P01", &gFileD11P01, },
#endif
#ifdef SKY_STORY
    [331] = { "D11P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [331] = { "D11P01c", &gFileD11P01c, },
#endif
#ifdef SKY_STORY
    [332] = { "D11P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [332] = { "D11P01m", &gFileD11P01m, },
#endif
    [333] = { "D11P02", &gFileD01P02, }, /* alias: data/map_bg/D11P02.bpl */
    [334] = { "D11P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D11P02c.bpc.lz */
#ifdef SKY_STORY
    [335] = { "D11P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [335] = { "D11P02m", &gFileD06P02m, }, /* alias: data/map_bg_lz/D11P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [336] = { "D11P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [336] = { "D11P03", &gFileD11P03, },
#endif
#ifdef SKY_STORY
    [337] = { "D11P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [337] = { "D11P03c", &gFileD11P03c, },
#endif
#ifdef SKY_STORY
    [338] = { "D11P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [338] = { "D11P03m", &gFileD11P03m, },
#endif
#ifdef SKY_STORY
    [339] = { "D12P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [339] = { "D12P01", &gFileD12P01, },
#endif
#ifdef SKY_STORY
    [340] = { "D12P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [340] = { "D12P01c", &gFileD12P01c, },
#endif
#ifdef SKY_STORY
    [341] = { "D12P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [341] = { "D12P01m", &gFileD12P01m, },
#endif
    [342] = { "D12P02", &gFileD01P02, }, /* alias: data/map_bg/D12P02.bpl */
    [343] = { "D12P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D12P02c.bpc.lz */
#ifdef SKY_STORY
    [344] = { "D12P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [344] = { "D12P02m", &gFileD06P02m, }, /* alias: data/map_bg_lz/D12P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [345] = { "D12P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [345] = { "D12P04", &gFileD12P04, },
#endif
#ifdef SKY_STORY
    [346] = { "D12P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [346] = { "D12P04c", &gFileD12P04c, },
#endif
#ifdef SKY_STORY
    [347] = { "D12P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [347] = { "D12P04m", &gFileD12P04m, },
#endif
#ifdef SKY_STORY
    [348] = { "D13P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [348] = { "D13P01", &gFileD13P01, },
#endif
#ifdef SKY_STORY
    [349] = { "D13P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [349] = { "D13P01c", &gFileD13P01c, },
#endif
#ifdef SKY_STORY
    [350] = { "D13P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [350] = { "D13P01m", &gFileD13P01m, },
#endif
    [351] = { "D13P02", &gFileD01P02, }, /* alias: data/map_bg/D13P02.bpl */
    [352] = { "D13P02c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D13P02c.bpc.lz */
#ifdef SKY_STORY
    [353] = { "D13P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [353] = { "D13P02m", &gFileD06P02m, }, /* alias: data/map_bg_lz/D13P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [354] = { "D13P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [354] = { "D13P03", &gFileD13P03, },
#endif
#ifdef SKY_STORY
    [355] = { "D13P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [355] = { "D13P03c", &gFileD13P03c, },
#endif
#ifdef SKY_STORY
    [356] = { "D13P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [356] = { "D13P03m", &gFileD13P03m, },
#endif
#ifdef SKY_STORY
    [357] = { "D14P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [357] = { "D14P01", &gFileD14P01, },
#endif
#ifdef SKY_STORY
    [358] = { "D14P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [358] = { "D14P01c", &gFileD14P01c, },
#endif
#ifdef SKY_STORY
    [359] = { "D14P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [359] = { "D14P01m", &gFileD14P01m, },
#endif
#ifdef SKY_STORY
    [360] = { "D15P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [360] = { "D15P01", &gFileD15P01, },
#endif
#ifdef SKY_STORY
    [361] = { "D15P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [361] = { "D15P01c", &gFileD15P01c, },
#endif
#ifdef SKY_STORY
    [362] = { "D15P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [362] = { "D15P01m", &gFileD15P01m, },
#endif
    [363] = { "D16P01", &gFileD01P02, }, /* alias: data/map_bg/D16P01.bpl */
    [364] = { "D16P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D16P01c.bpc.lz */
#ifdef SKY_STORY
    [365] = { "D16P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [365] = { "D16P01m", &gFileD16P01m, },
#endif
    [366] = { "D17P01", &gFileD01P02, }, /* alias: data/map_bg/D17P01.bpl */
    [367] = { "D17P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D17P01c.bpc.lz */
#ifdef SKY_STORY
    [368] = { "D17P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [368] = { "D17P01m", &gFileD17P01m, },
#endif
    [369] = { "D18P01", &gFileD01P02, }, /* alias: data/map_bg/D18P01.bpl */
    [370] = { "D18P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D18P01c.bpc.lz */
#ifdef SKY_STORY
    [371] = { "D18P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [371] = { "D18P01m", &gFileD18P01m, },
#endif
#ifdef SKY_STORY
    [372] = { "D19P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [372] = { "D19P01", &gFileD19P01, },
#endif
#ifdef SKY_STORY
    [373] = { "D19P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [373] = { "D19P01c", &gFileD19P01c, },
#endif
#ifdef SKY_STORY
    [374] = { "D19P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [374] = { "D19P01m", &gFileD19P01m, },
#endif
    [375] = { "D20P01", &gFileD01P02, }, /* alias: data/map_bg/D20P01.bpl */
    [376] = { "D20P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D20P01c.bpc.lz */
#ifdef SKY_STORY
    [377] = { "D20P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [377] = { "D20P01m", &gFileD20P01m, },
#endif
#ifdef SKY_STORY
    [378] = { "D21P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [378] = { "D21P01", &gFileD21P01, },
#endif
#ifdef SKY_STORY
    [379] = { "D21P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [379] = { "D21P01c", &gFileD21P01c, },
#endif
#ifdef SKY_STORY
    [380] = { "D21P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [380] = { "D21P01m", &gFileD21P01m, },
#endif
#ifdef SKY_STORY
    [381] = { "D22P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [381] = { "D22P01", &gFileD22P01, },
#endif
#ifdef SKY_STORY
    [382] = { "D22P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [382] = { "D22P01c", &gFileD22P01c, },
#endif
#ifdef SKY_STORY
    [383] = { "D22P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [383] = { "D22P01m", &gFileD22P01m, },
#endif
    [384] = { "D23P01", &gFileD01P02, }, /* alias: data/map_bg/D23P01.bpl */
    [385] = { "D23P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D23P01c.bpc.lz */
#ifdef SKY_STORY
    [386] = { "D23P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [386] = { "D23P01m", &gFileD23P01m, },
#endif
#ifdef SKY_STORY
    [387] = { "D24P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [387] = { "D24P01", &gFileD24P01, },
#endif
#ifdef SKY_STORY
    [388] = { "D24P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [388] = { "D24P01c", &gFileD24P01c, },
#endif
#ifdef SKY_STORY
    [389] = { "D24P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [389] = { "D24P01m", &gFileD24P01m, },
#endif
#ifdef SKY_STORY
    [390] = { "D24P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [390] = { "D24P02", &gFileD24P02, },
#endif
#ifdef SKY_STORY
    [391] = { "D24P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [391] = { "D24P02c", &gFileD24P02c, },
#endif
#ifdef SKY_STORY
    [392] = { "D24P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [392] = { "D24P02m", &gFileD24P02m, },
#endif
    [393] = { "D25P01", &gFileD01P02, }, /* alias: data/map_bg/D25P01.bpl */
    [394] = { "D25P01c", &gFileD01P02c, }, /* alias: data/map_bg_lz/D25P01c.bpc.lz */
#ifdef SKY_STORY
    [395] = { "D25P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [395] = { "D25P01m", &gFileD25P01m, },
#endif
#ifdef SKY_STORY
    [396] = { "ED0111A", &gFileED0111A, },
    [397] = { "ED0111Ac", &gFileED0111Ac, },
    [398] = { "ED0111Am", &gFileED0111Am, },
    [399] = { "ED0111B", &gFileED0111B, },
    [400] = { "ED0111Bc", &gFileED0111Bc, },
    [401] = { "ED0111Bm", &gFileED0111Bm, },
    [402] = { "ED0141A", &gFileED0141A, },
    [403] = { "ED0141Ac", &gFileED0141Ac, },
    [404] = { "ED0141Am", &gFileED0141Am, },
    [405] = { "ED0211A", &gFileED0211A, },
    [406] = { "ED0211Ac", &gFileED0211Ac, },
    [407] = { "ED0211Am", &gFileED0211Am, },
    [408] = { "ED0231A", &gFileED0231A, },
    [409] = { "ED0231Ac", &gFileED0231Ac, },
    [410] = { "ED0231Am", &gFileED0231Am, },
    [411] = { "ED0311A", &gFileED0311A, },
    [412] = { "ED0311Ac", &gFileED0311Ac, },
    [413] = { "ED0311Am", &gFileED0311Am, },
    [414] = { "ED0341A", &gFileED0341A, },
    [415] = { "ED0341Ac", &gFileED0341Ac, },
    [416] = { "ED0341Am", &gFileED0341Am, },
    [417] = { "ED0411A", &gFileED0411A, },
    [418] = { "ED0411A1", &gFileED0411A1, },
    [419] = { "ED0411Ac", &gFileED0411Ac, },
    [420] = { "ED0411Am", &gFileED0411Am, },
    [421] = { "ED0412A", &gFileED0412A, },
    [422] = { "ED0412Ac", &gFileED0412Ac, },
    [423] = { "ED0412Am", &gFileED0412Am, },
    [424] = { "ED0431A", &gFileED0431A, },
    [425] = { "ED0431Ac", &gFileED0431Ac, },
    [426] = { "ED0431Am", &gFileED0431Am, },
    [427] = { "ED0511A", &gFileED0511A, },
    [428] = { "ED0511Ac", &gFileED0511Ac, },
    [429] = { "ED0511Am", &gFileED0511Am, },
    [430] = { "ED0531A", &gFileED0531A, },
    [431] = { "ED0531Ac", &gFileED0531Ac, },
    [432] = { "ED0531Am", &gFileED0531Am, },
    [433] = { "ED0611A", &gFileED0611A, },
    [434] = { "ED0611Ac", &gFileED0611Ac, },
    [435] = { "ED0611Am", &gFileED0611Am, },
    [436] = { "ED0711A", &gFileED0711A, },
    [437] = { "ED0711Ac", &gFileED0711Ac, },
    [438] = { "ED0711Am", &gFileED0711Am, },
    [439] = { "ED0811A", &gFileED0811A, },
    [440] = { "ED0811Ac", &gFileED0811Ac, },
    [441] = { "ED0811Am", &gFileED0811Am, },
    [442] = { "ED0911A", &gFileED0911A, },
    [443] = { "ED0911Ac", &gFileED0911Ac, },
    [444] = { "ED0911Am", &gFileED0911Am, },
    [445] = { "ED1021A", &gFileED1021A, },
    [446] = { "ED1021Ac", &gFileED1021Ac, },
    [447] = { "ED1021Am", &gFileED1021Am, },
    [448] = { "ED1041A", &gFileED1041A, },
    [449] = { "ED1041Ac", &gFileED1041Ac, },
    [450] = { "ED1041Am", &gFileED1041Am, },
    [451] = { "ED1111A", &gFileED1111A, },
    [452] = { "ED1111Ac", &gFileED1111Ac, },
    [453] = { "ED1111Am", &gFileED1111Am, },
    [454] = { "ED1221A", &gFileED1221A, },
    [455] = { "ED1221Ac", &gFileED1221Ac, },
    [456] = { "ED1221Am", &gFileED1221Am, },
    [457] = { "ED1241A", &gFileED1241A, },
    [458] = { "ED1241Ac", &gFileED1241Ac, },
    [459] = { "ED1241Am", &gFileED1241Am, },
    [460] = { "ED1311A", &gFileED1311A, },
    [461] = { "ED1311Ac", &gFileED1311Ac, },
    [462] = { "ED1311Am", &gFileED1311Am, },
    [463] = { "ED1411A", &gFileED1411A, },
    [464] = { "ED1411Ac", &gFileED1411Ac, },
    [465] = { "ED1411Am", &gFileED1411Am, },
    [466] = { "ED1412A", &gFileED1412A, },
    [467] = { "ED1412A1", &gFileED1412A1, },
    [468] = { "ED1412Ac", &gFileED1412Ac, },
    [469] = { "ED1412Am", &gFileED1412Am, },
    [470] = { "ED1521A", &gFileED1521A, },
    [471] = { "ED1521Ac", &gFileED1521Ac, },
    [472] = { "ED1521Am", &gFileED1521Am, },
    [473] = { "ED1541A", &gFileED1541A, },
    [474] = { "ED1541Ac", &gFileED1541Ac, },
    [475] = { "ED1541Am", &gFileED1541Am, },
    [476] = { "ED1611A", &gFileED1611A, },
    [477] = { "ED1611Ac", &gFileED1611Ac, },
    [478] = { "ED1611Am", &gFileED1611Am, },
    [479] = { "ED1631A", &gFileED1631A, },
    [480] = { "ED1631Ac", &gFileED1631Ac, },
    [481] = { "ED1631Am", &gFileED1631Am, },
    [482] = { "ED1711A", &gFileED1711A, },
    [483] = { "ED1711Ac", &gFileED1711Ac, },
    [484] = { "ED1711Am", &gFileED1711Am, },
    [485] = { "ED1731A", &gFileED1731A, },
    [486] = { "ED1731Ac", &gFileED1731Ac, },
    [487] = { "ED1731Am", &gFileED1731Am, },
    [488] = { "ED1732A", &gFileED1732A, },
    [489] = { "ED1732Ac", &gFileED1732Ac, },
    [490] = { "ED1732Am", &gFileED1732Am, },
    [491] = { "ED1733A", &gFileED1733A, },
    [492] = { "ED1733Ac", &gFileED1733Ac, },
    [493] = { "ED1733Am", &gFileED1733Am, },
    [494] = { "ED1734A", &gFileED1734A, },
    [495] = { "ED1734Ac", &gFileED1734Ac, },
    [496] = { "ED1734Am", &gFileED1734Am, },
    [497] = { "ED1745A", &gFileED1745A, },
    [498] = { "ED1745Ac", &gFileED1745Ac, },
    [499] = { "ED1745Am", &gFileED1745Am, },
    [500] = { "ED1811A", &gFileED1811A, },
    [501] = { "ED1811Ac", &gFileED1811Ac, },
    [502] = { "ED1811Am", &gFileED1811Am, },
    [503] = { "ED1911A", &gFileED1911A, },
    [504] = { "ED1911Ac", &gFileED1911Ac, },
    [505] = { "ED1911Am", &gFileED1911Am, },
    [506] = { "ED2011A", &gFileED2011A, },
    [507] = { "ED2011Ac", &gFileED2011Ac, },
    [508] = { "ED2011Am", &gFileED2011Am, },
    [509] = { "ED2121A", &gFileED2121A, },
    [510] = { "ED2121Ac", &gFileED2121Ac, },
    [511] = { "ED2121Am", &gFileED2121Am, },
    [512] = { "ED2141A", &gFileED2141A, },
    [513] = { "ED2141Ac", &gFileED2141Ac, },
    [514] = { "ED2141Am", &gFileED2141Am, },
    [515] = { "ED2211A", &gFileED2211A, },
    [516] = { "ED2211Ac", &gFileED2211Ac, },
    [517] = { "ED2211Am", &gFileED2211Am, },
    [518] = { "ED2311A", &gFileED2311A, },
    [519] = { "ED2311Ac", &gFileED2311Ac, },
    [520] = { "ED2311Am", &gFileED2311Am, },
    [521] = { "ED2411A", &gFileED2411A, },
    [522] = { "ED2411Ac", &gFileED2411Ac, },
    [523] = { "ED2411Am", &gFileED2411Am, },
    [524] = { "ED2431B", &gFileED2431B, },
    [525] = { "ED2431Bc", &gFileED2431Bc, },
    [526] = { "ED2431Bm", &gFileED2431Bm, },
    [527] = { "ED2511A", &gFileED2511A, },
    [528] = { "ED2511Ac", &gFileED2511Ac, },
    [529] = { "ED2511Am", &gFileED2511Am, },
    [530] = { "ED2621A", &gFileED2621A, },
    [531] = { "ED2621Ac", &gFileED2621Ac, },
    [532] = { "ED2621Am", &gFileED2621Am, },
    [533] = { "ED2631A", &gFileED2631A, },
    [534] = { "ED2631Ac", &gFileED2631Ac, },
    [535] = { "ED2631Am", &gFileED2631Am, },
    [536] = { "ED2643A", &gFileED2643A, },
    [537] = { "ED2643Ac", &gFileED2643Ac, },
    [538] = { "ED2643Am", &gFileED2643Am, },
    [539] = { "ED2711A", &gFileED2711A, },
    [540] = { "ED2711A1", &gFileED2711A1, },
    [541] = { "ED2711Ac", &gFileED2711Ac, },
    [542] = { "ED2711Am", &gFileED2711Am, },
    [543] = { "ED2821A", &gFileED2821A, },
    [544] = { "ED2821Ac", &gFileED2821Ac, },
    [545] = { "ED2821Am", &gFileED2821Am, },
    [546] = { "ED2831A", &gFileED2831A, },
    [547] = { "ED2831Ac", &gFileED2831Ac, },
    [548] = { "ED2831Am", &gFileED2831Am, },
    [549] = { "ED2832A", &gFileED2832A, },
    [550] = { "ED2832Ac", &gFileED2832Ac, },
    [551] = { "ED2832Am", &gFileED2832Am, },
    [552] = { "ED2833A", &gFileED2833A, },
    [553] = { "ED2833Ac", &gFileED2833Ac, },
    [554] = { "ED2833Am", &gFileED2833Am, },
    [555] = { "ED2844A", &gFileED2844A, },
    [556] = { "ED2844Ac", &gFileED2844Ac, },
    [557] = { "ED2844Am", &gFileED2844Am, },
    [558] = { "ED2911A", &gFileED2911A, },
    [559] = { "ED2911Ac", &gFileED2911Ac, },
    [560] = { "ED2911Am", &gFileED2911Am, },
    [561] = { "ED3021A", &gFileED3021A, },
    [562] = { "ED3021Ac", &gFileED3021Ac, },
    [563] = { "ED3021Am", &gFileED3021Am, },
    [564] = { "ED3032A", &gFileED3032A, },
    [565] = { "ED3032Ac", &gFileED3032Ac, },
    [566] = { "ED3032Am", &gFileED3032Am, },
    [567] = { "ED3033A", &gFileED3033A, },
    [568] = { "ED3033Ac", &gFileED3033Ac, },
    [569] = { "ED3033Am", &gFileED3033Am, },
    [570] = { "ED3041A", &gFileED3041A, },
    [571] = { "ED3041Ac", &gFileED3041Ac, },
    [572] = { "ED3041Am", &gFileED3041Am, },
    [573] = { "ED3111A", &gFileED3111A, },
    [574] = { "ED3111Ac", &gFileED3111Ac, },
    [575] = { "ED3111Am", &gFileED3111Am, },
    [576] = { "ED3131A", &gFileED3131A, },
    [577] = { "ED3131Ac", &gFileED3131Ac, },
    [578] = { "ED3131Am", &gFileED3131Am, },
    [579] = { "ED3141A", &gFileED3141A, },
    [580] = { "ED3141Ac", &gFileED3141Ac, },
    [581] = { "ED3141Am", &gFileED3141Am, },
    [582] = { "ED3211A", &gFileED3211A, },
    [583] = { "ED3211Ac", &gFileED3211Ac, },
    [584] = { "ED3211Am", &gFileED3211Am, },
    [585] = { "ED3212A", &gFileED3212A, },
    [586] = { "ED3212Ac", &gFileED3211Ac, }, /* alias: data/map_bg_lz/ED3212Ac.bpc.tlz */
    [587] = { "ED3212Am", &gFileED3211Am, }, /* alias: data/map_bg_lz/ED3212Am.bma.lz */
    [588] = { "ED3213A", &gFileED3213A, },
    [589] = { "ED3213Ac", &gFileED3213Ac, },
    [590] = { "ED3213Am", &gFileED3213Am, },
    [591] = { "ED3214A", &gFileED3214A, },
    [592] = { "ED3214Ac", &gFileED3214Ac, },
    [593] = { "ED3214Am", &gFileED3214Am, },
    [594] = { "ED3231A", &gFileED3211A, }, /* alias: data/map_bg/ED3231A.bpl */
    [595] = { "ED3231Ac", &gFileED3211Ac, }, /* alias: data/map_bg_lz/ED3231Ac.bpc.tlz */
    [596] = { "ED3231Am", &gFileED3231Am, },
    [597] = { "ED3232A", &gFileED3212A, }, /* alias: data/map_bg/ED3232A.bpl */
    [598] = { "ED3232Ac", &gFileED3211Ac, }, /* alias: data/map_bg_lz/ED3232Ac.bpc.tlz */
    [599] = { "ED3232Am", &gFileED3232Am, },
    [600] = { "ED3233A", &gFileED3213A, }, /* alias: data/map_bg/ED3233A.bpl */
    [601] = { "ED3233Ac", &gFileED3213Ac, }, /* alias: data/map_bg_lz/ED3233Ac.bpc.tlz */
    [602] = { "ED3233Am", &gFileED3233Am, },
    [603] = { "ED3244A", &gFileED3244A, },
    [604] = { "ED3244Ac", &gFileED3244Ac, },
    [605] = { "ED3244Am", &gFileED3244Am, },
    [606] = { "ED7311A", &gFileED7311A, },
    [607] = { "ED7311A1", &gFileED7311A1, },
    [608] = { "ED7311Ac", &gFileED7311Ac, },
    [609] = { "ED7311Am", &gFileED7311Am, },
    [610] = { "ED7321A", &gFileED7321A, },
    [611] = { "ED7321Ac", &gFileED7321Ac, },
    [612] = { "ED7321Am", &gFileED7321Am, },
    [613] = { "ED7322A", &gFileED7322A, },
    [614] = { "ED7322Ac", &gFileED7322Ac, },
    [615] = { "ED7322Am", &gFileED7322Am, },
    [616] = { "ED7323A", &gFileED7323A, },
    [617] = { "ED7323Ac", &gFileED7323Ac, },
    [618] = { "ED7323Am", &gFileED7323Am, },
    [619] = { "ED7324A", &gFileED7323A, }, /* alias: data/map_bg/ED7324A.bpl */
    [620] = { "ED7324Ac", &gFileED7323Ac, }, /* alias: data/map_bg/ED7324Ac.bpc */
    [621] = { "ED7324Am", &gFileED7324Am, },
    [622] = { "ED7325A", &gFileED7323A, }, /* alias: data/map_bg/ED7325A.bpl */
    [623] = { "ED7325Ac", &gFileED7323Ac, }, /* alias: data/map_bg/ED7325Ac.bpc */
    [624] = { "ED7325Am", &gFileED7325Am, },
    [625] = { "ED7326A", &gFileED7326A, },
    [626] = { "ED7326Ac", &gFileED7326Ac, },
    [627] = { "ED7326Am", &gFileED7326Am, },
    [628] = { "ED7327A", &gFileED7327A, },
    [629] = { "ED7327Ac", &gFileED7327Ac, },
    [630] = { "ED7327Am", &gFileED7327Am, },
    [631] = { "ED7328A", &gFileED7328A, },
    [632] = { "ED7328A1", &gFileED7328A1, },
    [633] = { "ED7328Ac", &gFileED7328Ac, },
    [634] = { "ED7328Am", &gFileED7328Am, },
    [635] = { "ED7329A", &gFileED7329A, },
    [636] = { "ED7329Ac", &gFileED7329Ac, },
    [637] = { "ED7329Am", &gFileED7329Am, },
    [638] = { "ED7331A", &gFileED7331A, },
    [639] = { "ED7331A1", &gFileED7331A1, },
    [640] = { "ED7331Ac", &gFileED7331Ac, },
    [641] = { "ED7331Am", &gFileED7331Am, },
    [642] = { "ED7341A", &gFileED7341A, },
    [643] = { "ED7341Ac", &gFileED7341Ac, },
    [644] = { "ED7341Am", &gFileED7341Am, },
    [645] = { "ED7911A", &gFileED7911A, },
    [646] = { "ED7911Ac", &gFileED7911Ac, },
    [647] = { "ED7911Am", &gFileED7911Am, },
    [648] = { "ED7921A", &gFileED7941A, }, /* alias: data/map_bg/ED7921A.bpl */
    [649] = { "ED7921Ac", &gFileED7941Ac, }, /* alias: data/map_bg_lz/ED7921Ac.bpc.tlz */
    [650] = { "ED7921Am", &gFileED7921Am, },
    [651] = { "ED7941A", &gFileED7941A, },
    [652] = { "ED7941Ac", &gFileED7941Ac, },
    [653] = { "ED7941Am", &gFileED7941Am, },
    [654] = { "ED7951A", &gFileED7951A, },
    [655] = { "ED7951Ac", &gFileED7951Ac, },
    [656] = { "ED7951Am", &gFileED7951Am, },
    [657] = { "ED7961A", &gFileED7961A, },
    [658] = { "ED7961Ac", &gFileED7961Ac, },
    [659] = { "ED7961Am", &gFileED7961Am, },
    [660] = { "ED7971A", &gFileED7961A, }, /* alias: data/map_bg/ED7971A.bpl */
    [661] = { "ED7971Ac", &gFileED7961Ac, }, /* alias: data/map_bg_lz/ED7971Ac.bpc.tlz */
    [662] = { "ED7971Am", &gFileED7971Am, },
    [663] = { "EG0101A", &gFileEG0101A, },
    [664] = { "EG0101A1", &gFileEG0101A1, },
    [665] = { "EG0101Ac", &gFileEG0101Ac, },
    [666] = { "EG0101Am", &gFileEG0101Am, },
    [667] = { "EG0101B", &gFileEG0101B, },
    [668] = { "EG0101B1", &gFileEG0101B1, },
    [669] = { "EG0101B2m", &gFileEG0101B2m, },
    [670] = { "EG0101Bc", &gFileEG0101Bc, },
    [671] = { "EG0101Bm", &gFileEG0101Bm, },
    [672] = { "EG0101C", &gFileEG0101C, },
    [673] = { "EG0101Cc", &gFileEG0101Cc, },
    [674] = { "EG0101Cm", &gFileEG0101Cm, },
    [675] = { "EG0102A", &gFileEG0102A, },
    [676] = { "EG0102Ac", &gFileEG0102Ac, },
    [677] = { "EG0102Am", &gFileEG0102Am, },
    [678] = { "EG0103A", &gFileEG0103A, },
    [679] = { "EG0103Ac", &gFileEG0103Ac, },
    [680] = { "EG0103Am", &gFileEG0103Am, },
    [681] = { "EG0104A", &gFileEG0104A, },
    [682] = { "EG0104A2m", &gFileEG0104A2m, },
    [683] = { "EG0104Ac", &gFileEG0104Ac, },
    [684] = { "EG0104Am", &gFileEG0104Am, },
    [685] = { "EG0104C", &gFileEG0104C, },
    [686] = { "EG0104Cc", &gFileEG0104Cc, },
    [687] = { "EG0104Cm", &gFileEG0104Cm, },
    [688] = { "EG0105A", &gFileEG0105A, },
    [689] = { "EG0105A1", &gFileEG0105A1, },
    [690] = { "EG0105Ac", &gFileEG0105Ac, },
    [691] = { "EG0105Am", &gFileEG0105Am, },
    [692] = { "EG0105C", &gFileEG0105C, },
    [693] = { "EG0105C1", &gFileEG0105C1, },
    [694] = { "EG0105Cc", &gFileEG0105Cc, },
    [695] = { "EG0105Cm", &gFileEG0105Cm, },
    [696] = { "EG0106B", &gFileEG0106B, },
    [697] = { "EG0106Bc", &gFileEG0106Bc, },
    [698] = { "EG0106Bm", &gFileEG0106Bm, },
    [699] = { "EG0107A", &gFileEG0107A, },
    [700] = { "EG0107Ac", &gFileEG0107Ac, },
    [701] = { "EG0107Am", &gFileEG0107Am, },
    [702] = { "EG0107C", &gFileEG0107C, },
    [703] = { "EG0107CS", &gFileEG0107CS, },
    [704] = { "EG0108A", &gFileEG0108A, },
    [705] = { "EG0108Ac", &gFileEG0108Ac, },
    [706] = { "EG0108Am", &gFileEG0108Am, },
    [707] = { "EG0109A", &gFileEG0109A, },
    [708] = { "EG0109Ac", &gFileEG0109Ac, },
    [709] = { "EG0109Am", &gFileEG0109Am, },
    [710] = { "EG0110A", &gFileEG0110A, },
    [711] = { "EG0110A1", &gFileEG0110A1, },
    [712] = { "EG0110Ac", &gFileEG0110Ac, },
    [713] = { "EG0110Am", &gFileEG0110Am, },
    [714] = { "EH0199A", &gFileEH0199A, },
    [715] = { "EH0199A1", &gFileEH0199A1, },
    [716] = { "EH0199Ac", &gFileEH0199Ac, },
    [717] = { "EH0199Am", &gFileEH0199Am, },
    [718] = { "EH0199D", &gFileEH0199D, },
    [719] = { "EH0199D1", &gFileEH0199D1, },
    [720] = { "EH0199Dc", &gFileEH0199Dc, },
    [721] = { "EH0199Dm", &gFileEH0199Dm, },
    [722] = { "EH0199E", &gFileEH0199E, },
    [723] = { "EH0199E1", &gFileEH0199D1, }, /* alias: data/map_bg_anim/EH0199E1.bpa */
    [724] = { "EH0199Ec", &gFileEH0199Dc, }, /* alias: data/map_bg/EH0199Ec.bpc */
    [725] = { "EH0199Em", &gFileEH0199Dm, }, /* alias: data/map_bg_lz/EH0199Em.bma.lz */
    [726] = { "EH0299A", &gFileEH0299A, },
    [727] = { "EH0299A1", &gFileEH0299A1, },
    [728] = { "EH0299Ac", &gFileEH0299Ac, },
    [729] = { "EH0299Am", &gFileEH0299Am, },
    [730] = { "EH0299C", &gFileEH0299C, },
    [731] = { "EH0299C1", &gFileEH0299C1, },
    [732] = { "EH0299Cc", &gFileEH0299Cc, },
    [733] = { "EH0299Cm", &gFileEH0299Cm, },
    [734] = { "EHAZE1A", &gFileEHAZE1A, },
    [735] = { "EHAZE1Ac", &gFileEHAZE1Ac, },
    [736] = { "EHAZE1Am", &gFileEHAZE1Am, },
    [737] = { "EP0101A", &gFileEP0101A, },
    [738] = { "EP0101A1", &gFileEP0101A1, },
    [739] = { "EP0101Ac", &gFileEP0101Ac, },
    [740] = { "EP0101Am", &gFileEP0101Am, },
    [741] = { "EP0102A", &gFileEP0102A, },
    [742] = { "EP0102A1", &gFileEP0102A1, },
    [743] = { "EP0102Ac", &gFileEP0102Ac, },
    [744] = { "EP0102Am", &gFileEP0102Am, },
    [745] = { "EP0103A", &gFileEP0101A, }, /* alias: data/map_bg/EP0103A.bpl */
    [746] = { "EP0103A1", &gFileEP0101A1, }, /* alias: data/map_bg_anim/EP0103A1.bpa */
    [747] = { "EP0103Ac", &gFileEP0103Ac, },
    [748] = { "EP0103Am", &gFileEP0103Am, },
    [749] = { "EP0104A", &gFileEP0104A, },
    [750] = { "EP0104Ac", &gFileEP0104Ac, },
    [751] = { "EP0104Am", &gFileEP0104Am, },
    [752] = { "EP0201A", &gFileEP0201A, },
    [753] = { "EP0201Ac", &gFileEP0201Ac, },
    [754] = { "EP0201Am", &gFileEP0201Am, },
    [755] = { "EP0301A", &gFileEP0301A, },
    [756] = { "EP0301A1", &gFileEP0301A1, },
    [757] = { "EP0301Ac", &gFileEP0301Ac, },
    [758] = { "EP0301Am", &gFileEP0301Am, },
    [759] = { "EP0401C", &gFileEP0401C, },
    [760] = { "EP0401Cc", &gFileEP0401Cc, },
    [761] = { "EP0401Cm", &gFileEP0401Cm, },
    [762] = { "EP0501A", &gFileEP0501A, },
    [763] = { "EP0501Ac", &gFileEP0501Ac, },
    [764] = { "EP0501Am", &gFileEP0501Am, },
    [765] = { "EP0502A", &gFileEP0502A, },
    [766] = { "EP0502A2m", &gFileEP0502A2m, },
    [767] = { "EP0502Ac", &gFileEP0502Ac, },
    [768] = { "EP0502Am", &gFileEP0502Am, },
    [769] = { "EP0503A", &gFileEP0503A, },
    [770] = { "EP0503Ac", &gFileEP0503Ac, },
    [771] = { "EP0503Am", &gFileEP0503Am, },
    [772] = { "EP0504A", &gFileEP0504A, },
    [773] = { "EP0504Ac", &gFileEP0504Ac, },
    [774] = { "EP0504Am", &gFileEP0504Am, },
    [775] = { "EP0601A", &gFileEP0601A, },
    [776] = { "EP0601Ac", &gFileEP0601Ac, },
    [777] = { "EP0601Am", &gFileEP0601Am, },
    [778] = { "EP0701A", &gFileEP0701A, },
    [779] = { "EP0701Ac", &gFileEP0701Ac, },
    [780] = { "EP0701Am", &gFileEP0701Am, },
    [781] = { "EP0801A", &gFileEP0801A, },
    [782] = { "EP0801Ac", &gFileEP0801Ac, },
    [783] = { "EP0801Am", &gFileEP0801Am, },
    [784] = { "EP0901A", &gFileEP0901A, },
    [785] = { "EP0901Ac", &gFileEP0901Ac, },
    [786] = { "EP0901Am", &gFileEP0901Am, },
    [787] = { "EP1001A", &gFileEP1001A, },
    [788] = { "EP1001A1", &gFileEP1001A1, },
    [789] = { "EP1001Ac", &gFileEP1001Ac, },
    [790] = { "EP1001Am", &gFileEP1001Am, },
    [791] = { "EP1101A", &gFileEP1101A, },
    [792] = { "EP1101A1", &gFileEP1101A1, },
    [793] = { "EP1101Ac", &gFileEP1101Ac, },
    [794] = { "EP1101Am", &gFileEP1101Am, },
    [795] = { "EP1201A", &gFileEP1201A, },
    [796] = { "EP1201Ac", &gFileEP1201Ac, },
    [797] = { "EP1201Am", &gFileEP1201Am, },
    [798] = { "EP1202A", &gFileEP1202A, },
    [799] = { "EP1202Ac", &gFileEP1202Ac, },
    [800] = { "EP1202Am", &gFileEP1202Am, },
    [801] = { "EP1301A", &gFileEP1301A, },
    [802] = { "EP1301Ac", &gFileEP1301Ac, },
    [803] = { "EP1301Am", &gFileEP1301Am, },
    [804] = { "EP1401A", &gFileEP1401A, },
    [805] = { "EP1401A1", &gFileEP1401A1, },
    [806] = { "EP1401Ac", &gFileEP1401Ac, },
    [807] = { "EP1401Am", &gFileEP1401Am, },
    [808] = { "EP1402A", &gFileEP1401A, },
    [809] = { "EP1402A1", &gFileEP1401A1, },
    [810] = { "EP1402Ac", &gFileEP1401Ac, },
    [811] = { "EP1402Am", &gFileEP1402Am, },
    [812] = { "EP1501A", &gFileEP1501A, },
    [813] = { "EP1501A1", &gFileEP1501A1, },
    [814] = { "EP1501Ac", &gFileEP1501Ac, },
    [815] = { "EP1501Am", &gFileEP1501Am, },
    [816] = { "EP2601A", &gFileEP2601A, },
    [817] = { "EP2601Ac", &gFileEP2601Ac, },
    [818] = { "EP2601Am", &gFileEP2601Am, },
    [819] = { "ES0101A", &gFileES0101A, },
    [820] = { "ES0101Ac", &gFileES0101Ac, },
    [821] = { "ES0101Am", &gFileES0101Am, },
    [822] = { "ES0201A", &gFileES0201A, },
    [823] = { "ES0201Ac", &gFileES0201Ac, },
    [824] = { "ES0201Am", &gFileES0201Am, },
    [825] = { "ET0101A", &gFileET0101A, },
    [826] = { "ET0101A1", &gFileET0101A1, },
    [827] = { "ET0101Ac", &gFileET0101Ac, },
    [828] = { "ET0101Am", &gFileET0101Am, },
    [829] = { "ET0102A", &gFileET0102A, },
    [830] = { "ET0102A1", &gFileET0102A1, },
    [831] = { "ET0102Ac", &gFileET0102Ac, },
    [832] = { "ET0102Am", &gFileET0102Am, },
    [833] = { "ET0103A", &gFileET0103A, },
    [834] = { "ET0103Ac", &gFileET0103Ac, },
    [835] = { "ET0103Am", &gFileET0103Am, },
    [836] = { "EV0101A", &gFileEV0101A, },
    [837] = { "EV0101A1", &gFileEV0101A1, },
    [838] = { "EV0101Ac", &gFileEV0101Ac, },
    [839] = { "EV0101Am", &gFileEV0101Am, },
    [840] = { "EV0103A", &gFileEV0103A, },
    [841] = { "EV0103Ac", &gFileEV0103Ac, },
    [842] = { "EV0103Am", &gFileEV0103Am, },
    [843] = { "EV0104B", &gFileEV0104B, },
    [844] = { "EV0104Bc", &gFileEV0104Bc, },
    [845] = { "EV0104Bm", &gFileEV0104Bm, },
    [846] = { "EV0105B", &gFileEV0105B, },
    [847] = { "EV0105Bc", &gFileEV0105Bc, },
    [848] = { "EV0105Bm", &gFileEV0105Bm, },
    [849] = { "EV0107B", &gFileEV0107B, },
    [850] = { "EV0107Bc", &gFileEV0107Bc, },
    [851] = { "EV0107Bm", &gFileEV0107Bm, },
    [852] = { "EV0203A", &gFileEV0203A, },
    [853] = { "EV0203Ac", &gFileEV0203Ac, },
    [854] = { "EV0203Am", &gFileEV0203Am, },
    [855] = { "EV0206A", &gFileEV0206A, },
    [856] = { "EV0206Ac", &gFileEV0206Ac, },
    [857] = { "EV0206Am", &gFileEV0206Am, },
    [858] = { "EV0208A", &gFileEV0208A, },
    [859] = { "EV0208Ac", &gFileEV0208Ac, },
    [860] = { "EV0208Am", &gFileEV0208Am, },
    [861] = { "EV0303A", &gFileEV0303A, },
    [862] = { "EV0303Ac", &gFileEV0303Ac, },
    [863] = { "EV0303Am", &gFileEV0303Am, },
    [864] = { "EV0305C", &gFileEV0305C, },
    [865] = { "EV0305Cc", &gFileEV0305Cc, },
    [866] = { "EV0305Cm", &gFileEV0305Cm, },
    [867] = { "EV0306A", &gFileEV0306A, },
    [868] = { "EV0306Ac", &gFileEV0306Ac, },
    [869] = { "EV0306Am", &gFileEV0306Am, },
    [870] = { "EV0306B", &gFileEV0306B, },
    [871] = { "EV0306Bc", &gFileEV0306Bc, },
    [872] = { "EV0306Bm", &gFileEV0306Bm, },
    [873] = { "EV0307A", &gFileEV0307A, },
    [874] = { "EV0307Ac", &gFileEV0307Ac, },
    [875] = { "EV0307Am", &gFileEV0307Am, },
    [876] = { "EV0308A", &gFileEV0308A, },
    [877] = { "EV0308Ac", &gFileEV0308Ac, },
    [878] = { "EV0308Am", &gFileEV0308Am, },
    [879] = { "EV0309A", &gFileEV0309A, },
    [880] = { "EV0309Ac", &gFileEV0309Ac, },
    [881] = { "EV0309Am", &gFileEV0309Am, },
    [882] = { "EV0311A", &gFileEV0311A, },
    [883] = { "EV0311Ac", &gFileEV0311Ac, },
    [884] = { "EV0311Am", &gFileEV0311Am, },
    [885] = { "EV0312A", &gFileEV0312A, },
    [886] = { "EV0312Ac", &gFileEV0312Ac, },
    [887] = { "EV0312Am", &gFileEV0312Am, },
    [888] = { "EV0401A", &gFileEV0401A, },
    [889] = { "EV0401Ac", &gFileEV0401Ac, },
    [890] = { "EV0401Am", &gFileEV0401Am, },
    [891] = { "EV0501A", &gFileEV0501A, },
    [892] = { "EV0501Ac", &gFileEV0501Ac, },
    [893] = { "EV0501Am", &gFileEV0501Am, },
    [894] = { "EV0502A", &gFileEV0502A, },
    [895] = { "EV0502Ac", &gFileEV0502Ac, },
    [896] = { "EV0502Am", &gFileEV0502Am, },
    [897] = { "EV0503A", &gFileEV0503A, },
    [898] = { "EV0503Ac", &gFileEV0503Ac, },
    [899] = { "EV0503Am", &gFileEV0503Am, },
    [900] = { "EV0904A", &gFileEV0904A, },
    [901] = { "EV0904A1", &gFileEV0904A1, },
    [902] = { "EV0904Ac", &gFileEV0904Ac, },
    [903] = { "EV0904Am", &gFileEV0904Am, },
    [904] = { "EV1001C", &gFileEV1001C, },
    [905] = { "EV1001C1", &gFileEV1001C1, },
    [906] = { "EV1001Cc", &gFileEV1001Cc, },
    [907] = { "EV1001Cm", &gFileEV1001Cm, },
    [908] = { "EV1003C", &gFileEV1003C, },
    [909] = { "EV1003C1", &gFileEV1003C1, },
    [910] = { "EV1003Cc", &gFileEV1003Cc, },
    [911] = { "EV1003Cm", &gFileEV1003Cm, },
    [912] = { "EV1403A", &gFileEV1403A, },
    [913] = { "EV1403Ac", &gFileEV1403Ac, },
    [914] = { "EV1403Am", &gFileEV1403Am, },
    [915] = { "EV1404A", &gFileEV1404A, },
    [916] = { "EV1404Ac", &gFileEV1404Ac, },
    [917] = { "EV1404Am", &gFileEV1404Am, },
    [918] = { "EV1501A", &gFileEV1501A, },
    [919] = { "EV1501Ac", &gFileEV1501Ac, },
    [920] = { "EV1501Am", &gFileEV1501Am, },
    [921] = { "EV1502A", &gFileEV1502A, },
    [922] = { "EV1502Ac", &gFileEV1502Ac, },
    [923] = { "EV1502Am", &gFileEV1502Am, },
    [924] = { "EV1702A", &gFileEV1702A, },
    [925] = { "EV1702Ac", &gFileEV1702Ac, },
    [926] = { "EV1702Am", &gFileEV1702Am, },
    [927] = { "EV1901A", &gFileEV1901A, },
    [928] = { "EV1901Ac", &gFileEV1901Ac, },
    [929] = { "EV1901Am", &gFileEV1901Am, },
    [930] = { "EV1902A", &gFileEV1902A, },
    [931] = { "EV1902Ac", &gFileEV1902Ac, },
    [932] = { "EV1902Am", &gFileEV1902Am, },
    [933] = { "EV1903A", &gFileEV1903A, },
    [934] = { "EV1903Ac", &gFileEV1903Ac, },
    [935] = { "EV1903Am", &gFileEV1903Am, },
    [936] = { "EV1904A", &gFileEV1904A, },
    [937] = { "EV1904Ac", &gFileEV1904Ac, },
    [938] = { "EV1904Am", &gFileEV1904Am, },
    [939] = { "EV1905A", &gFileEV1905A, },
    [940] = { "EV1905Ac", &gFileEV1905Ac, },
    [941] = { "EV1905Am", &gFileEV1905Am, },
    [942] = { "EV1906A", &gFileEV1906A, },
    [943] = { "EV1906Ac", &gFileEV1906Ac, },
    [944] = { "EV1906Am", &gFileEV1906Am, },
    [945] = { "EV2101A", &gFileEV2101A, },
    [946] = { "EV2101Ac", &gFileEV2101Ac, },
    [947] = { "EV2101Am", &gFileEV2101Am, },
    [948] = { "EV2102A", &gFileEV2102A, },
    [949] = { "EV2102Ac", &gFileEV2102Ac, },
    [950] = { "EV2102Am", &gFileEV2102Am, },
    [951] = { "EV2102B", &gFileEV2102B, },
    [952] = { "EV2102Bc", &gFileEV2102Ac, }, /* alias: data/map_bg_lz/EV2102Bc.bpc.tlz */
    [953] = { "EV2102Bm", &gFileEV2102Am, }, /* alias: data/map_bg_lz/EV2102Bm.bma.lz */
    [954] = { "EV2203A", &gFileEV2203A, },
    [955] = { "EV2203Ac", &gFileEV2203Ac, },
    [956] = { "EV2203Am", &gFileEV2203Am, },
    [957] = { "EV2301A", &gFileEV2301A, },
    [958] = { "EV2301Ac", &gFileEV2301Ac, },
    [959] = { "EV2301Am", &gFileEV2301Am, },
    [960] = { "EV2304A", &gFileEV2304A, },
    [961] = { "EV2304A1", &gFileEV2304A1, },
    [962] = { "EV2304Ac", &gFileEV2304Ac, },
    [963] = { "EV2304Am", &gFileEV2304Am, },
    [964] = { "EV2401A", &gFileEV2401A, },
    [965] = { "EV2401A1", &gFileEV2401A1, },
    [966] = { "EV2401Ac", &gFileEV2401Ac, },
    [967] = { "EV2401Am", &gFileEV2401Am, },
    [968] = { "EV2402A", &gFileEV2402A, },
    [969] = { "EV2402A1", &gFileEV2402A1, },
    [970] = { "EV2402Ac", &gFileEV2402Ac, },
    [971] = { "EV2402Am", &gFileEV2402Am, },
    [972] = { "EV2403A", &gFileEV2403A, },
    [973] = { "EV2403Ac", &gFileEV2403Ac, },
    [974] = { "EV2403Am", &gFileEV2403Am, },
    [975] = { "EV2404A", &gFileEV2404A, },
    [976] = { "EV2404Ac", &gFileEV2404Ac, },
    [977] = { "EV2404Am", &gFileEV2404Am, },
    [978] = { "EV2405A", &gFileEV2405A, },
    [979] = { "EV2405Ac", &gFileEV2405Ac, },
    [980] = { "EV2405Am", &gFileEV2405Am, },
    [981] = { "EV2406A", &gFileEV2406A, },
    [982] = { "EV2406Ac", &gFileEV2406Ac, },
    [983] = { "EV2406Am", &gFileEV2406Am, },
    [984] = { "EV2409A", &gFileEV2409A, },
    [985] = { "EV2409A1", &gFileEV2409A1, },
    [986] = { "EV2409Ac", &gFileEV2409Ac, },
    [987] = { "EV2409Am", &gFileEV2409Am, },
    [988] = { "EV2602A", &gFileEV2602A, },
    [989] = { "EV2602Ac", &gFileEV2602Ac, },
    [990] = { "EV2602Am", &gFileEV2602Am, },
    [991] = { "EV2603A", &gFileEV2603A, },
    [992] = { "EV2603Ac", &gFileEV2603Ac, },
    [993] = { "EV2603Am", &gFileEV2603Am, },
    [994] = { "EV2605A", &gFileEV2605A, },
    [995] = { "EV2605Ac", &gFileEV2605Ac, },
    [996] = { "EV2605Am", &gFileEV2605Am, },
    [997] = { "EV2607A", &gFileEV2607A, },
    [998] = { "EV2607Ac", &gFileEV2607Ac, },
    [999] = { "EV2607Am", &gFileEV2607Am, },
    [1000] = { "EV2609A", &gFileEV2609A, },
    [1001] = { "EV2609A1", &gFileEV2609A1, },
    [1002] = { "EV2609Ac", &gFileEV2609Ac, },
    [1003] = { "EV2609Am", &gFileEV2609Am, },
    [1004] = { "EV2610A", &gFileEV2610A, },
    [1005] = { "EV2610Ac", &gFileEV2610Ac, },
    [1006] = { "EV2610Am", &gFileEV2610Am, },
    [1007] = { "EV2611A", &gFileEV2611A, },
    [1008] = { "EV2611Ac", &gFileEV2611Ac, },
    [1009] = { "EV2611Am", &gFileEV2611Am, },
    [1010] = { "EV3701A", &gFileEV3701A, },
    [1011] = { "EV3701Ac", &gFileEV3701Ac, },
    [1012] = { "EV3701Am", &gFileEV3701Am, },
    [1013] = { "EV3702A", &gFileEV3702A, },
    [1014] = { "EV3702Ac", &gFileEV3702Ac, },
    [1015] = { "EV3702Am", &gFileEV3702Am, },
    [1016] = { "EV3703A", &gFileEV3703A, },
    [1017] = { "EV3703Ac", &gFileEV3703Ac, },
    [1018] = { "EV3703Am", &gFileEV3703Am, },
    [1019] = { "EW0002A", &gFileES0101A, }, /* alias: data/map_bg/EW0002A.bpl */
    [1020] = { "EW0002Ac", &gFileEW0002Ac, },
    [1021] = { "EW0002Am", &gFileEW0002Am, },
    [1022] = { "EW0003A", &gFileES0101A, }, /* alias: data/map_bg/EW0003A.bpl */
    [1023] = { "EW0003Ac", &gFileEW0003Ac, },
    [1024] = { "EW0003Am", &gFileEW0003Am, },
    [1025] = { "EW0004A", &gFileES0101A, }, /* alias: data/map_bg/EW0004A.bpl */
    [1026] = { "EW0004Ac", &gFileEW0004Ac, },
    [1027] = { "EW0004Am", &gFileEW0004Am, },
    [1028] = { "EW0005A", &gFileES0101A, }, /* alias: data/map_bg/EW0005A.bpl */
    [1029] = { "EW0005Ac", &gFileEW0005Ac, },
    [1030] = { "EW0005Am", &gFileEW0005Am, },
    [1031] = { "EW0006A", &gFileES0101A, }, /* alias: data/map_bg/EW0006A.bpl */
    [1032] = { "EW0006Ac", &gFileEW0006Ac, },
    [1033] = { "EW0006Am", &gFileEW0006Am, },
    [1034] = { "EW0007A", &gFileES0101A, }, /* alias: data/map_bg/EW0007A.bpl */
    [1035] = { "EW0007Ac", &gFileEW0007Ac, },
    [1036] = { "EW0007Am", &gFileEW0007Am, },
    [1037] = { "EW0008A", &gFileES0101A, }, /* alias: data/map_bg/EW0008A.bpl */
    [1038] = { "EW0008Ac", &gFileEW0008Ac, },
    [1039] = { "EW0008Am", &gFileEW0008Am, },
    [1040] = { "EX1602A", &gFileEX1602A, },
    [1041] = { "EX1602A1", &gFileEX1602A1, },
    [1042] = { "EX1602Ac", &gFileEX1602Ac, },
    [1043] = { "EX1602Am", &gFileEX1602Am, },
    [1044] = { "EX1703A", &gFileEX1703A, },
    [1045] = { "EX1703Ac", &gFileEX1703Ac, },
    [1046] = { "EX1703Am", &gFileEX1703Am, },
#endif
#ifdef SKY_STORY
    [396 + SKY_GROUND_FILES] = { "H01P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [396 + SKY_GROUND_FILES] = { "H01P01", &gFileH01P01, },
#endif
#ifdef SKY_STORY
    [397 + SKY_GROUND_FILES] = { "H01P01W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [397 + SKY_GROUND_FILES] = { "H01P01W", &gFileH01P01W, },
#endif
#ifdef SKY_STORY
    [398 + SKY_GROUND_FILES] = { "H01P01W1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [398 + SKY_GROUND_FILES] = { "H01P01W1", &gFileH01P01W1, },
#endif
#ifdef SKY_STORY
    [399 + SKY_GROUND_FILES] = { "H01P01Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [399 + SKY_GROUND_FILES] = { "H01P01Wc", &gFileH01P01Wc, },
#endif
#ifdef SKY_STORY
    [400 + SKY_GROUND_FILES] = { "H01P01Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [400 + SKY_GROUND_FILES] = { "H01P01Wm", &gFileH01P01Wm, },
#endif
#ifdef SKY_STORY
    [401 + SKY_GROUND_FILES] = { "H01P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [401 + SKY_GROUND_FILES] = { "H01P01c", &gFileH01P01c, },
#endif
#ifdef SKY_STORY
    [402 + SKY_GROUND_FILES] = { "H01P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [402 + SKY_GROUND_FILES] = { "H01P01m", &gFileH01P01m, },
#endif
#ifdef SKY_STORY
    [403 + SKY_GROUND_FILES] = { "H01P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [403 + SKY_GROUND_FILES] = { "H01P02", &gFileH01P02, },
#endif
#ifdef SKY_STORY
    [404 + SKY_GROUND_FILES] = { "H01P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [404 + SKY_GROUND_FILES] = { "H01P02c", &gFileH01P02c, },
#endif
#ifdef SKY_STORY
    [405 + SKY_GROUND_FILES] = { "H01P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [405 + SKY_GROUND_FILES] = { "H01P02m", &gFileH01P02m, },
#endif
#ifdef SKY_STORY
    [406 + SKY_GROUND_FILES] = { "H01P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [406 + SKY_GROUND_FILES] = { "H01P03", &gFileH01P03, },
#endif
#ifdef SKY_STORY
    [407 + SKY_GROUND_FILES] = { "H01P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [407 + SKY_GROUND_FILES] = { "H01P03c", &gFileH01P03c, },
#endif
#ifdef SKY_STORY
    [408 + SKY_GROUND_FILES] = { "H01P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [408 + SKY_GROUND_FILES] = { "H01P03m", &gFileH01P03m, },
#endif
#ifdef SKY_STORY
    [409 + SKY_GROUND_FILES] = { "H02P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [409 + SKY_GROUND_FILES] = { "H02P01", &gFileH02P01, },
#endif
#ifdef SKY_STORY
    [410 + SKY_GROUND_FILES] = { "H02P01W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [410 + SKY_GROUND_FILES] = { "H02P01W", &gFileH01P01W, }, /* alias: data/map_bg/H02P01W.bpl */
#endif
#ifdef SKY_STORY
    [411 + SKY_GROUND_FILES] = { "H02P01W1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [411 + SKY_GROUND_FILES] = { "H02P01W1", &gFileH02P01W1, },
#endif
#ifdef SKY_STORY
    [412 + SKY_GROUND_FILES] = { "H02P01Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [412 + SKY_GROUND_FILES] = { "H02P01Wc", &gFileH02P01Wc, },
#endif
#ifdef SKY_STORY
    [413 + SKY_GROUND_FILES] = { "H02P01Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [413 + SKY_GROUND_FILES] = { "H02P01Wm", &gFileH02P01Wm, },
#endif
#ifdef SKY_STORY
    [414 + SKY_GROUND_FILES] = { "H02P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [414 + SKY_GROUND_FILES] = { "H02P01c", &gFileH02P01c, },
#endif
#ifdef SKY_STORY
    [415 + SKY_GROUND_FILES] = { "H02P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [415 + SKY_GROUND_FILES] = { "H02P01m", &gFileH02P01m, },
#endif
#ifdef SKY_STORY
    [416 + SKY_GROUND_FILES] = { "H02P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [416 + SKY_GROUND_FILES] = { "H02P02", &gFileH02P02, },
#endif
#ifdef SKY_STORY
    [417 + SKY_GROUND_FILES] = { "H02P02W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [417 + SKY_GROUND_FILES] = { "H02P02W", &gFileW05, }, /* alias: data/map_bg/H02P02W.bpl */
#endif
#ifdef SKY_STORY
    [418 + SKY_GROUND_FILES] = { "H02P02Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [418 + SKY_GROUND_FILES] = { "H02P02Wc", &gFileH02P02Wc, },
#endif
#ifdef SKY_STORY
    [419 + SKY_GROUND_FILES] = { "H02P02Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [419 + SKY_GROUND_FILES] = { "H02P02Wm", &gFileH02P02Wm, },
#endif
#ifdef SKY_STORY
    [420 + SKY_GROUND_FILES] = { "H02P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [420 + SKY_GROUND_FILES] = { "H02P02c", &gFileH02P02c, },
#endif
#ifdef SKY_STORY
    [421 + SKY_GROUND_FILES] = { "H02P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [421 + SKY_GROUND_FILES] = { "H02P02m", &gFileH02P02m, },
#endif
#ifdef SKY_STORY
    [422 + SKY_GROUND_FILES] = { "H02P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [422 + SKY_GROUND_FILES] = { "H02P03", &gFileH02P03, },
#endif
#ifdef SKY_STORY
    [423 + SKY_GROUND_FILES] = { "H02P03W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [423 + SKY_GROUND_FILES] = { "H02P03W", &gFileH02P03W, },
#endif
#ifdef SKY_STORY
    [424 + SKY_GROUND_FILES] = { "H02P03W1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [424 + SKY_GROUND_FILES] = { "H02P03W1", &gFileH02P03W1, },
#endif
#ifdef SKY_STORY
    [425 + SKY_GROUND_FILES] = { "H02P03Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [425 + SKY_GROUND_FILES] = { "H02P03Wc", &gFileH02P03Wc, },
#endif
#ifdef SKY_STORY
    [426 + SKY_GROUND_FILES] = { "H02P03Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [426 + SKY_GROUND_FILES] = { "H02P03Wm", &gFileH02P03Wm, },
#endif
#ifdef SKY_STORY
    [427 + SKY_GROUND_FILES] = { "H02P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [427 + SKY_GROUND_FILES] = { "H02P03c", &gFileH02P03c, },
#endif
#ifdef SKY_STORY
    [428 + SKY_GROUND_FILES] = { "H02P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [428 + SKY_GROUND_FILES] = { "H02P03m", &gFileH02P03m, },
#endif
#ifdef SKY_STORY
    [429 + SKY_GROUND_FILES] = { "H03P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [429 + SKY_GROUND_FILES] = { "H03P01", &gFileH03P01, },
#endif
#ifdef SKY_STORY
    [430 + SKY_GROUND_FILES] = { "H03P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [430 + SKY_GROUND_FILES] = { "H03P01c", &gFileH03P01c, },
#endif
#ifdef SKY_STORY
    [431 + SKY_GROUND_FILES] = { "H03P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [431 + SKY_GROUND_FILES] = { "H03P01m", &gFileH03P01m, },
#endif
#ifdef SKY_STORY
    [432 + SKY_GROUND_FILES] = { "H04P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [432 + SKY_GROUND_FILES] = { "H04P01", &gFileH04P01, },
#endif
#ifdef SKY_STORY
    [433 + SKY_GROUND_FILES] = { "H04P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [433 + SKY_GROUND_FILES] = { "H04P01c", &gFileH04P01c, },
#endif
#ifdef SKY_STORY
    [434 + SKY_GROUND_FILES] = { "H04P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [434 + SKY_GROUND_FILES] = { "H04P01m", &gFileH04P01m, },
#endif
#ifdef SKY_STORY
    [435 + SKY_GROUND_FILES] = { "H04P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [435 + SKY_GROUND_FILES] = { "H04P02", &gFileH04P02, },
#endif
#ifdef SKY_STORY
    [436 + SKY_GROUND_FILES] = { "H04P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [436 + SKY_GROUND_FILES] = { "H04P02c", &gFileH04P02c, },
#endif
#ifdef SKY_STORY
    [437 + SKY_GROUND_FILES] = { "H04P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [437 + SKY_GROUND_FILES] = { "H04P02m", &gFileH04P02m, },
#endif
#ifdef SKY_STORY
    [438 + SKY_GROUND_FILES] = { "H05P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [438 + SKY_GROUND_FILES] = { "H05P01", &gFileH05P01, },
#endif
#ifdef SKY_STORY
    [439 + SKY_GROUND_FILES] = { "H05P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [439 + SKY_GROUND_FILES] = { "H05P01c", &gFileH05P01c, },
#endif
#ifdef SKY_STORY
    [440 + SKY_GROUND_FILES] = { "H05P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [440 + SKY_GROUND_FILES] = { "H05P01m", &gFileH05P01m, },
#endif
#ifdef SKY_STORY
    [441 + SKY_GROUND_FILES] = { "H05P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [441 + SKY_GROUND_FILES] = { "H05P02", &gFileH05P02, },
#endif
#ifdef SKY_STORY
    [442 + SKY_GROUND_FILES] = { "H05P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [442 + SKY_GROUND_FILES] = { "H05P02c", &gFileH05P02c, },
#endif
#ifdef SKY_STORY
    [443 + SKY_GROUND_FILES] = { "H05P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [443 + SKY_GROUND_FILES] = { "H05P02m", &gFileH05P02m, },
#endif
#ifdef SKY_STORY
    [444 + SKY_GROUND_FILES] = { "H06P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [444 + SKY_GROUND_FILES] = { "H06P01", &gFileH06P01, },
#endif
#ifdef SKY_STORY
    [445 + SKY_GROUND_FILES] = { "H06P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [445 + SKY_GROUND_FILES] = { "H06P01c", &gFileH06P01c, },
#endif
#ifdef SKY_STORY
    [446 + SKY_GROUND_FILES] = { "H06P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [446 + SKY_GROUND_FILES] = { "H06P01m", &gFileH06P01m, },
#endif
#ifdef SKY_STORY
    [447 + SKY_GROUND_FILES] = { "H06P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [447 + SKY_GROUND_FILES] = { "H06P02", &gFileH06P02, },
#endif
#ifdef SKY_STORY
    [448 + SKY_GROUND_FILES] = { "H06P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [448 + SKY_GROUND_FILES] = { "H06P02c", &gFileH06P02c, },
#endif
#ifdef SKY_STORY
    [449 + SKY_GROUND_FILES] = { "H06P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [449 + SKY_GROUND_FILES] = { "H06P02m", &gFileH06P02m, },
#endif
#ifdef SKY_STORY
    [450 + SKY_GROUND_FILES] = { "H06P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [450 + SKY_GROUND_FILES] = { "H06P03", &gFileH06P03, },
#endif
#ifdef SKY_STORY
    [451 + SKY_GROUND_FILES] = { "H06P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [451 + SKY_GROUND_FILES] = { "H06P03c", &gFileH06P03c, },
#endif
#ifdef SKY_STORY
    [452 + SKY_GROUND_FILES] = { "H06P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [452 + SKY_GROUND_FILES] = { "H06P03m", &gFileH06P03m, },
#endif
#ifdef SKY_STORY
    [453 + SKY_GROUND_FILES] = { "H06P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [453 + SKY_GROUND_FILES] = { "H06P04", &gFileH06P04, },
#endif
#ifdef SKY_STORY
    [454 + SKY_GROUND_FILES] = { "H06P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [454 + SKY_GROUND_FILES] = { "H06P04c", &gFileH06P04c, },
#endif
#ifdef SKY_STORY
    [455 + SKY_GROUND_FILES] = { "H06P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [455 + SKY_GROUND_FILES] = { "H06P04m", &gFileH06P04m, },
#endif
#ifdef SKY_STORY
    [456 + SKY_GROUND_FILES] = { "H06P05", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [456 + SKY_GROUND_FILES] = { "H06P05", &gFileH06P05, },
#endif
#ifdef SKY_STORY
    [457 + SKY_GROUND_FILES] = { "H06P051", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [457 + SKY_GROUND_FILES] = { "H06P051", &gFileH06P051, },
#endif
#ifdef SKY_STORY
    [458 + SKY_GROUND_FILES] = { "H06P05c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [458 + SKY_GROUND_FILES] = { "H06P05c", &gFileH06P05c, },
#endif
#ifdef SKY_STORY
    [459 + SKY_GROUND_FILES] = { "H06P05m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [459 + SKY_GROUND_FILES] = { "H06P05m", &gFileH06P05m, },
#endif
#ifdef SKY_STORY
    [460 + SKY_GROUND_FILES] = { "H06P06", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [460 + SKY_GROUND_FILES] = { "H06P06", &gFileH06P06, },
#endif
#ifdef SKY_STORY
    [461 + SKY_GROUND_FILES] = { "H06P06c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [461 + SKY_GROUND_FILES] = { "H06P06c", &gFileH06P06c, },
#endif
#ifdef SKY_STORY
    [462 + SKY_GROUND_FILES] = { "H06P06m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [462 + SKY_GROUND_FILES] = { "H06P06m", &gFileH06P06m, },
#endif
#ifdef SKY_STORY
    [463 + SKY_GROUND_FILES] = { "H07P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [463 + SKY_GROUND_FILES] = { "H07P01", &gFileH07P01, },
#endif
#ifdef SKY_STORY
    [464 + SKY_GROUND_FILES] = { "H07P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [464 + SKY_GROUND_FILES] = { "H07P01c", &gFileH07P01c, },
#endif
#ifdef SKY_STORY
    [465 + SKY_GROUND_FILES] = { "H07P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [465 + SKY_GROUND_FILES] = { "H07P01m", &gFileH07P01m, },
#endif
#ifdef SKY_STORY
    [466 + SKY_GROUND_FILES] = { "H07P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [466 + SKY_GROUND_FILES] = { "H07P02", &gFileH07P02, },
#endif
#ifdef SKY_STORY
    [467 + SKY_GROUND_FILES] = { "H07P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [467 + SKY_GROUND_FILES] = { "H07P02c", &gFileH07P02c, },
#endif
#ifdef SKY_STORY
    [468 + SKY_GROUND_FILES] = { "H07P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [468 + SKY_GROUND_FILES] = { "H07P02m", &gFileH07P02m, },
#endif
#ifdef SKY_STORY
    [469 + SKY_GROUND_FILES] = { "H07P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [469 + SKY_GROUND_FILES] = { "H07P03", &gFileH07P03, },
#endif
#ifdef SKY_STORY
    [470 + SKY_GROUND_FILES] = { "H07P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [470 + SKY_GROUND_FILES] = { "H07P03c", &gFileH07P03c, },
#endif
#ifdef SKY_STORY
    [471 + SKY_GROUND_FILES] = { "H07P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [471 + SKY_GROUND_FILES] = { "H07P03m", &gFileH07P03m, },
#endif
#ifdef SKY_STORY
    [472 + SKY_GROUND_FILES] = { "H07P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [472 + SKY_GROUND_FILES] = { "H07P04", &gFileH07P04, },
#endif
#ifdef SKY_STORY
    [473 + SKY_GROUND_FILES] = { "H07P04W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [473 + SKY_GROUND_FILES] = { "H07P04W", &gFileH07P04W, },
#endif
#ifdef SKY_STORY
    [474 + SKY_GROUND_FILES] = { "H07P04W1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [474 + SKY_GROUND_FILES] = { "H07P04W1", &gFileH07P04W1, },
#endif
#ifdef SKY_STORY
    [475 + SKY_GROUND_FILES] = { "H07P04Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [475 + SKY_GROUND_FILES] = { "H07P04Wc", &gFileH07P04Wc, },
#endif
#ifdef SKY_STORY
    [476 + SKY_GROUND_FILES] = { "H07P04Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [476 + SKY_GROUND_FILES] = { "H07P04Wm", &gFileH07P04Wm, },
#endif
#ifdef SKY_STORY
    [477 + SKY_GROUND_FILES] = { "H07P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [477 + SKY_GROUND_FILES] = { "H07P04c", &gFileH07P04c, },
#endif
#ifdef SKY_STORY
    [478 + SKY_GROUND_FILES] = { "H07P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [478 + SKY_GROUND_FILES] = { "H07P04m", &gFileH07P04m, },
#endif
#ifdef SKY_STORY
    [479 + SKY_GROUND_FILES] = { "H07P05", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [479 + SKY_GROUND_FILES] = { "H07P05", &gFileH07P05, },
#endif
#ifdef SKY_STORY
    [480 + SKY_GROUND_FILES] = { "H07P05c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [480 + SKY_GROUND_FILES] = { "H07P05c", &gFileH07P05c, },
#endif
#ifdef SKY_STORY
    [481 + SKY_GROUND_FILES] = { "H07P05m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [481 + SKY_GROUND_FILES] = { "H07P05m", &gFileH07P05m, },
#endif
#ifdef SKY_STORY
    [482 + SKY_GROUND_FILES] = { "H07P06", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [482 + SKY_GROUND_FILES] = { "H07P06", &gFileH07P06, },
#endif
#ifdef SKY_STORY
    [483 + SKY_GROUND_FILES] = { "H07P06c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [483 + SKY_GROUND_FILES] = { "H07P06c", &gFileH07P06c, },
#endif
#ifdef SKY_STORY
    [484 + SKY_GROUND_FILES] = { "H07P06m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [484 + SKY_GROUND_FILES] = { "H07P06m", &gFileH07P06m, },
#endif
#ifdef SKY_STORY
    [485 + SKY_GROUND_FILES] = { "H07P07", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [485 + SKY_GROUND_FILES] = { "H07P07", &gFileH07P07, },
#endif
#ifdef SKY_STORY
    [486 + SKY_GROUND_FILES] = { "H07P07c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [486 + SKY_GROUND_FILES] = { "H07P07c", &gFileH07P07c, },
#endif
#ifdef SKY_STORY
    [487 + SKY_GROUND_FILES] = { "H07P07m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [487 + SKY_GROUND_FILES] = { "H07P07m", &gFileH07P07m, },
#endif
#ifdef SKY_STORY
    [488 + SKY_GROUND_FILES] = { "H07P08", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [488 + SKY_GROUND_FILES] = { "H07P08", &gFileH07P08, },
#endif
#ifdef SKY_STORY
    [489 + SKY_GROUND_FILES] = { "H07P08c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [489 + SKY_GROUND_FILES] = { "H07P08c", &gFileH07P08c, },
#endif
#ifdef SKY_STORY
    [490 + SKY_GROUND_FILES] = { "H07P08m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [490 + SKY_GROUND_FILES] = { "H07P08m", &gFileH07P08m, },
#endif
#ifdef SKY_STORY
    [491 + SKY_GROUND_FILES] = { "H08P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [491 + SKY_GROUND_FILES] = { "H08P01", &gFileH08P01, },
#endif
#ifdef SKY_STORY
    [492 + SKY_GROUND_FILES] = { "H08P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [492 + SKY_GROUND_FILES] = { "H08P011", &gFileH08P011, },
#endif
#ifdef SKY_STORY
    [493 + SKY_GROUND_FILES] = { "H08P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [493 + SKY_GROUND_FILES] = { "H08P01c", &gFileH08P01c, },
#endif
#ifdef SKY_STORY
    [494 + SKY_GROUND_FILES] = { "H08P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [494 + SKY_GROUND_FILES] = { "H08P01m", &gFileH08P01m, },
#endif
#ifdef SKY_STORY
    [495 + SKY_GROUND_FILES] = { "H09P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [495 + SKY_GROUND_FILES] = { "H09P01", &gFileH09P01, },
#endif
#ifdef SKY_STORY
    [496 + SKY_GROUND_FILES] = { "H09P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [496 + SKY_GROUND_FILES] = { "H09P01c", &gFileH09P01c, },
#endif
#ifdef SKY_STORY
    [497 + SKY_GROUND_FILES] = { "H09P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [497 + SKY_GROUND_FILES] = { "H09P01m", &gFileH09P01m, },
#endif
#ifdef SKY_STORY
    [498 + SKY_GROUND_FILES] = { "H09P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [498 + SKY_GROUND_FILES] = { "H09P02", &gFileH09P02, },
#endif
#ifdef SKY_STORY
    [499 + SKY_GROUND_FILES] = { "H09P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [499 + SKY_GROUND_FILES] = { "H09P02c", &gFileH09P02c, },
#endif
#ifdef SKY_STORY
    [500 + SKY_GROUND_FILES] = { "H09P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [500 + SKY_GROUND_FILES] = { "H09P02m", &gFileH09P02m, },
#endif
#ifdef SKY_STORY
    [501 + SKY_GROUND_FILES] = { "H10P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [501 + SKY_GROUND_FILES] = { "H10P01", &gFileH10P01, },
#endif
#ifdef SKY_STORY
    [502 + SKY_GROUND_FILES] = { "H10P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [502 + SKY_GROUND_FILES] = { "H10P01c", &gFileH10P01c, },
#endif
#ifdef SKY_STORY
    [503 + SKY_GROUND_FILES] = { "H10P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [503 + SKY_GROUND_FILES] = { "H10P01m", &gFileH10P01m, },
#endif
#ifdef SKY_STORY
    [504 + SKY_GROUND_FILES] = { "H10P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [504 + SKY_GROUND_FILES] = { "H10P02", &gFileH10P02, },
#endif
#ifdef SKY_STORY
    [505 + SKY_GROUND_FILES] = { "H10P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [505 + SKY_GROUND_FILES] = { "H10P02c", &gFileH10P02c, },
#endif
#ifdef SKY_STORY
    [506 + SKY_GROUND_FILES] = { "H10P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [506 + SKY_GROUND_FILES] = { "H10P02m", &gFileH10P02m, },
#endif
#ifdef SKY_STORY
    [507 + SKY_GROUND_FILES] = { "H11P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [507 + SKY_GROUND_FILES] = { "H11P01", &gFileH11P01, },
#endif
#ifdef SKY_STORY
    [508 + SKY_GROUND_FILES] = { "H11P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [508 + SKY_GROUND_FILES] = { "H11P01c", &gFileH11P01c, },
#endif
#ifdef SKY_STORY
    [509 + SKY_GROUND_FILES] = { "H11P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [509 + SKY_GROUND_FILES] = { "H11P01m", &gFileH11P01m, },
#endif
#ifdef SKY_STORY
    [510 + SKY_GROUND_FILES] = { "H12P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [510 + SKY_GROUND_FILES] = { "H12P01", &gFileH12P01, },
#endif
#ifdef SKY_STORY
    [511 + SKY_GROUND_FILES] = { "H12P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [511 + SKY_GROUND_FILES] = { "H12P011", &gFileH12P011, },
#endif
#ifdef SKY_STORY
    [512 + SKY_GROUND_FILES] = { "H12P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [512 + SKY_GROUND_FILES] = { "H12P01c", &gFileH12P01c, },
#endif
#ifdef SKY_STORY
    [513 + SKY_GROUND_FILES] = { "H12P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [513 + SKY_GROUND_FILES] = { "H12P01m", &gFileH12P01m, },
#endif
#ifdef SKY_STORY
    [514 + SKY_GROUND_FILES] = { "H13P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [514 + SKY_GROUND_FILES] = { "H13P01", &gFileH13P01, },
#endif
#ifdef SKY_STORY
    [515 + SKY_GROUND_FILES] = { "H13P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [515 + SKY_GROUND_FILES] = { "H13P011", &gFileH13P011, },
#endif
#ifdef SKY_STORY
    [516 + SKY_GROUND_FILES] = { "H13P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [516 + SKY_GROUND_FILES] = { "H13P01c", &gFileH13P01c, },
#endif
#ifdef SKY_STORY
    [517 + SKY_GROUND_FILES] = { "H13P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [517 + SKY_GROUND_FILES] = { "H13P01m", &gFileH13P01m, },
#endif
#ifdef SKY_STORY
    [518 + SKY_GROUND_FILES] = { "H13P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [518 + SKY_GROUND_FILES] = { "H13P02", &gFileH13P02, },
#endif
#ifdef SKY_STORY
    [519 + SKY_GROUND_FILES] = { "H13P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [519 + SKY_GROUND_FILES] = { "H13P02c", &gFileH13P02c, },
#endif
#ifdef SKY_STORY
    [520 + SKY_GROUND_FILES] = { "H13P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [520 + SKY_GROUND_FILES] = { "H13P02m", &gFileH13P02m, },
#endif
#ifdef SKY_STORY
    [521 + SKY_GROUND_FILES] = { "H13P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [521 + SKY_GROUND_FILES] = { "H13P03", &gFileH13P03, },
#endif
#ifdef SKY_STORY
    [522 + SKY_GROUND_FILES] = { "H13P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [522 + SKY_GROUND_FILES] = { "H13P03c", &gFileH13P03c, },
#endif
#ifdef SKY_STORY
    [523 + SKY_GROUND_FILES] = { "H13P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [523 + SKY_GROUND_FILES] = { "H13P03m", &gFileH13P03m, },
#endif
#ifdef SKY_STORY
    [524 + SKY_GROUND_FILES] = { "H13P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [524 + SKY_GROUND_FILES] = { "H13P04", &gFileH13P04, },
#endif
#ifdef SKY_STORY
    [525 + SKY_GROUND_FILES] = { "H13P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [525 + SKY_GROUND_FILES] = { "H13P04c", &gFileH13P04c, },
#endif
#ifdef SKY_STORY
    [526 + SKY_GROUND_FILES] = { "H13P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [526 + SKY_GROUND_FILES] = { "H13P04m", &gFileH13P04m, },
#endif
#ifdef SKY_STORY
    [527 + SKY_GROUND_FILES] = { "H14P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [527 + SKY_GROUND_FILES] = { "H14P01", &gFileH14P01, },
#endif
#ifdef SKY_STORY
    [528 + SKY_GROUND_FILES] = { "H14P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [528 + SKY_GROUND_FILES] = { "H14P01c", &gFileH14P01c, },
#endif
#ifdef SKY_STORY
    [529 + SKY_GROUND_FILES] = { "H14P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [529 + SKY_GROUND_FILES] = { "H14P01m", &gFileH14P01m, },
#endif
#ifdef SKY_STORY
    [530 + SKY_GROUND_FILES] = { "H15P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [530 + SKY_GROUND_FILES] = { "H15P01", &gFileH15P01, },
#endif
#ifdef SKY_STORY
    [531 + SKY_GROUND_FILES] = { "H15P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [531 + SKY_GROUND_FILES] = { "H15P01c", &gFileH15P01c, },
#endif
#ifdef SKY_STORY
    [532 + SKY_GROUND_FILES] = { "H15P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [532 + SKY_GROUND_FILES] = { "H15P01m", &gFileH15P01m, },
#endif
#ifdef SKY_STORY
    [533 + SKY_GROUND_FILES] = { "H16P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [533 + SKY_GROUND_FILES] = { "H16P01", &gFileH16P01, },
#endif
#ifdef SKY_STORY
    [534 + SKY_GROUND_FILES] = { "H16P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [534 + SKY_GROUND_FILES] = { "H16P01c", &gFileH16P01c, },
#endif
#ifdef SKY_STORY
    [535 + SKY_GROUND_FILES] = { "H16P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [535 + SKY_GROUND_FILES] = { "H16P01m", &gFileH16P01m, },
#endif
#ifdef SKY_STORY
    [536 + SKY_GROUND_FILES] = { "H17P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [536 + SKY_GROUND_FILES] = { "H17P01", &gFileH17P01, },
#endif
#ifdef SKY_STORY
    [537 + SKY_GROUND_FILES] = { "H17P01W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [537 + SKY_GROUND_FILES] = { "H17P01W", &gFileH17P01W, },
#endif
#ifdef SKY_STORY
    [538 + SKY_GROUND_FILES] = { "H17P01W1", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [538 + SKY_GROUND_FILES] = { "H17P01W1", &gFileH17P01W1, },
#endif
#ifdef SKY_STORY
    [539 + SKY_GROUND_FILES] = { "H17P01Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [539 + SKY_GROUND_FILES] = { "H17P01Wc", &gFileH17P01Wc, },
#endif
#ifdef SKY_STORY
    [540 + SKY_GROUND_FILES] = { "H17P01Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [540 + SKY_GROUND_FILES] = { "H17P01Wm", &gFileH17P01Wm, },
#endif
#ifdef SKY_STORY
    [541 + SKY_GROUND_FILES] = { "H17P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [541 + SKY_GROUND_FILES] = { "H17P01c", &gFileH17P01c, },
#endif
#ifdef SKY_STORY
    [542 + SKY_GROUND_FILES] = { "H17P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [542 + SKY_GROUND_FILES] = { "H17P01m", &gFileH17P01m, },
#endif
#ifdef SKY_STORY
    [543 + SKY_GROUND_FILES] = { "H18P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [543 + SKY_GROUND_FILES] = { "H18P01", &gFileH18P01, },
#endif
#ifdef SKY_STORY
    [544 + SKY_GROUND_FILES] = { "H18P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [544 + SKY_GROUND_FILES] = { "H18P011", &gFileH18P011, },
#endif
#ifdef SKY_STORY
    [545 + SKY_GROUND_FILES] = { "H18P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [545 + SKY_GROUND_FILES] = { "H18P01c", &gFileH18P01c, },
#endif
#ifdef SKY_STORY
    [546 + SKY_GROUND_FILES] = { "H18P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [546 + SKY_GROUND_FILES] = { "H18P01m", &gFileH18P01m, },
#endif
#ifdef SKY_STORY
    [547 + SKY_GROUND_FILES] = { "H19P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [547 + SKY_GROUND_FILES] = { "H19P01", &gFileH19P01, },
#endif
#ifdef SKY_STORY
    [548 + SKY_GROUND_FILES] = { "H19P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [548 + SKY_GROUND_FILES] = { "H19P011", &gFileH19P011, },
#endif
#ifdef SKY_STORY
    [549 + SKY_GROUND_FILES] = { "H19P01W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [549 + SKY_GROUND_FILES] = { "H19P01W", &gFileH19P01W, },
#endif
#ifdef SKY_STORY
    [550 + SKY_GROUND_FILES] = { "H19P01Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [550 + SKY_GROUND_FILES] = { "H19P01Wc", &gFileH19P01Wc, },
#endif
#ifdef SKY_STORY
    [551 + SKY_GROUND_FILES] = { "H19P01Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [551 + SKY_GROUND_FILES] = { "H19P01Wm", &gFileH19P01Wm, },
#endif
#ifdef SKY_STORY
    [552 + SKY_GROUND_FILES] = { "H19P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [552 + SKY_GROUND_FILES] = { "H19P01c", &gFileH19P01c, },
#endif
#ifdef SKY_STORY
    [553 + SKY_GROUND_FILES] = { "H19P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [553 + SKY_GROUND_FILES] = { "H19P01m", &gFileH19P01m, },
#endif
#ifdef SKY_STORY
    [554 + SKY_GROUND_FILES] = { "H20P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [554 + SKY_GROUND_FILES] = { "H20P01", &gFileH20P01, },
#endif
#ifdef SKY_STORY
    [555 + SKY_GROUND_FILES] = { "H20P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [555 + SKY_GROUND_FILES] = { "H20P01c", &gFileH20P01c, },
#endif
#ifdef SKY_STORY
    [556 + SKY_GROUND_FILES] = { "H20P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [556 + SKY_GROUND_FILES] = { "H20P01m", &gFileH20P01m, },
#endif
#ifdef SKY_STORY
    [557 + SKY_GROUND_FILES] = { "H21P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [557 + SKY_GROUND_FILES] = { "H21P01", &gFileH21P01, },
#endif
#ifdef SKY_STORY
    [558 + SKY_GROUND_FILES] = { "H21P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [558 + SKY_GROUND_FILES] = { "H21P01m", &gFileH21P01m, },
#endif
#ifdef SKY_STORY
    [559 + SKY_GROUND_FILES] = { "H21P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [559 + SKY_GROUND_FILES] = { "H21P02", &gFileH21P02, },
#endif
#ifdef SKY_STORY
    [560 + SKY_GROUND_FILES] = { "H21P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [560 + SKY_GROUND_FILES] = { "H21P02m", &gFileH21P02m, },
#endif
#ifdef SKY_STORY
    [561 + SKY_GROUND_FILES] = { "H21c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [561 + SKY_GROUND_FILES] = { "H21c", &gFileH21c, },
#endif
#ifdef SKY_STORY
    [562 + SKY_GROUND_FILES] = { "H22P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [562 + SKY_GROUND_FILES] = { "H22P01", &gFileH22P01, },
#endif
#ifdef SKY_STORY
    [563 + SKY_GROUND_FILES] = { "H22P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [563 + SKY_GROUND_FILES] = { "H22P01c", &gFileH22P01c, },
#endif
#ifdef SKY_STORY
    [564 + SKY_GROUND_FILES] = { "H22P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [564 + SKY_GROUND_FILES] = { "H22P01m", &gFileH22P01m, },
#endif
#ifdef SKY_STORY
    [565 + SKY_GROUND_FILES] = { "H23P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [565 + SKY_GROUND_FILES] = { "H23P01", &gFileH23P01, },
#endif
#ifdef SKY_STORY
    [566 + SKY_GROUND_FILES] = { "H23P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [566 + SKY_GROUND_FILES] = { "H23P011", &gFileH23P011, },
#endif
#ifdef SKY_STORY
    [567 + SKY_GROUND_FILES] = { "H23P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [567 + SKY_GROUND_FILES] = { "H23P01c", &gFileH23P01c, },
#endif
#ifdef SKY_STORY
    [568 + SKY_GROUND_FILES] = { "H23P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [568 + SKY_GROUND_FILES] = { "H23P01m", &gFileH23P01m, },
#endif
#ifdef SKY_STORY
    [569 + SKY_GROUND_FILES] = { "H24P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [569 + SKY_GROUND_FILES] = { "H24P01", &gFileH24P01, },
#endif
#ifdef SKY_STORY
    [570 + SKY_GROUND_FILES] = { "H24P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [570 + SKY_GROUND_FILES] = { "H24P01c", &gFileH24P01c, },
#endif
#ifdef SKY_STORY
    [571 + SKY_GROUND_FILES] = { "H24P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [571 + SKY_GROUND_FILES] = { "H24P01m", &gFileH24P01m, },
#endif
#ifdef SKY_STORY
    [572 + SKY_GROUND_FILES] = { "H25P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [572 + SKY_GROUND_FILES] = { "H25P01", &gFileH25P01, },
#endif
#ifdef SKY_STORY
    [573 + SKY_GROUND_FILES] = { "H25P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [573 + SKY_GROUND_FILES] = { "H25P01c", &gFileH25P01c, },
#endif
#ifdef SKY_STORY
    [574 + SKY_GROUND_FILES] = { "H25P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [574 + SKY_GROUND_FILES] = { "H25P01m", &gFileH25P01m, },
#endif
#ifdef SKY_STORY
    [575 + SKY_GROUND_FILES] = { "H26P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [575 + SKY_GROUND_FILES] = { "H26P01", &gFileH26P01, },
#endif
#ifdef SKY_STORY
    [576 + SKY_GROUND_FILES] = { "H26P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [576 + SKY_GROUND_FILES] = { "H26P01c", &gFileH26P01c, },
#endif
#ifdef SKY_STORY
    [577 + SKY_GROUND_FILES] = { "H26P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [577 + SKY_GROUND_FILES] = { "H26P01m", &gFileH26P01m, },
#endif
#ifdef SKY_STORY
    [578 + SKY_GROUND_FILES] = { "H27P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [578 + SKY_GROUND_FILES] = { "H27P01", &gFileH27P01, },
#endif
#ifdef SKY_STORY
    [579 + SKY_GROUND_FILES] = { "H27P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [579 + SKY_GROUND_FILES] = { "H27P01c", &gFileH27P01c, },
#endif
#ifdef SKY_STORY
    [580 + SKY_GROUND_FILES] = { "H27P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [580 + SKY_GROUND_FILES] = { "H27P01m", &gFileH27P01m, },
#endif
#ifdef SKY_STORY
    [581 + SKY_GROUND_FILES] = { "H28P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [581 + SKY_GROUND_FILES] = { "H28P01", &gFileH28P01, },
#endif
#ifdef SKY_STORY
    [582 + SKY_GROUND_FILES] = { "H28P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [582 + SKY_GROUND_FILES] = { "H28P01c", &gFileH28P01c, },
#endif
#ifdef SKY_STORY
    [583 + SKY_GROUND_FILES] = { "H28P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [583 + SKY_GROUND_FILES] = { "H28P01m", &gFileH28P01m, },
#endif
#ifdef SKY_STORY
    [584 + SKY_GROUND_FILES] = { "H28P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [584 + SKY_GROUND_FILES] = { "H28P02", &gFileH28P02, },
#endif
#ifdef SKY_STORY
    [585 + SKY_GROUND_FILES] = { "H28P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [585 + SKY_GROUND_FILES] = { "H28P02c", &gFileH28P02c, },
#endif
#ifdef SKY_STORY
    [586 + SKY_GROUND_FILES] = { "H28P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [586 + SKY_GROUND_FILES] = { "H28P02m", &gFileH28P02m, },
#endif
#ifdef SKY_STORY
    [587 + SKY_GROUND_FILES] = { "H29P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [587 + SKY_GROUND_FILES] = { "H29P01", &gFileH29P01, },
#endif
#ifdef SKY_STORY
    [588 + SKY_GROUND_FILES] = { "H29P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [588 + SKY_GROUND_FILES] = { "H29P01c", &gFileH29P01c, },
#endif
#ifdef SKY_STORY
    [589 + SKY_GROUND_FILES] = { "H29P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [589 + SKY_GROUND_FILES] = { "H29P01m", &gFileH29P01m, },
#endif
#ifdef SKY_STORY
    [590 + SKY_GROUND_FILES] = { "H29P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [590 + SKY_GROUND_FILES] = { "H29P02", &gFileH29P02, },
#endif
#ifdef SKY_STORY
    [591 + SKY_GROUND_FILES] = { "H29P021", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [591 + SKY_GROUND_FILES] = { "H29P021", &gFileH29P021, },
#endif
#ifdef SKY_STORY
    [592 + SKY_GROUND_FILES] = { "H29P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [592 + SKY_GROUND_FILES] = { "H29P02c", &gFileH29P02c, },
#endif
#ifdef SKY_STORY
    [593 + SKY_GROUND_FILES] = { "H29P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [593 + SKY_GROUND_FILES] = { "H29P02m", &gFileH29P02m, },
#endif
#ifdef SKY_STORY
    [594 + SKY_GROUND_FILES] = { "H29P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [594 + SKY_GROUND_FILES] = { "H29P03", &gFileH29P03, },
#endif
#ifdef SKY_STORY
    [595 + SKY_GROUND_FILES] = { "H29P03W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [595 + SKY_GROUND_FILES] = { "H29P03W", &gFileH29P03W, },
#endif
#ifdef SKY_STORY
    [596 + SKY_GROUND_FILES] = { "H29P03Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [596 + SKY_GROUND_FILES] = { "H29P03Wc", &gFileH29P03Wc, },
#endif
#ifdef SKY_STORY
    [597 + SKY_GROUND_FILES] = { "H29P03Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [597 + SKY_GROUND_FILES] = { "H29P03Wm", &gFileH29P03Wm, },
#endif
#ifdef SKY_STORY
    [598 + SKY_GROUND_FILES] = { "H29P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [598 + SKY_GROUND_FILES] = { "H29P03c", &gFileH29P03c, },
#endif
#ifdef SKY_STORY
    [599 + SKY_GROUND_FILES] = { "H29P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [599 + SKY_GROUND_FILES] = { "H29P03m", &gFileH29P03m, },
#endif
#ifdef SKY_STORY
    [600 + SKY_GROUND_FILES] = { "H29P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [600 + SKY_GROUND_FILES] = { "H29P04", &gFileH29P04, },
#endif
#ifdef SKY_STORY
    [601 + SKY_GROUND_FILES] = { "H29P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [601 + SKY_GROUND_FILES] = { "H29P04c", &gFileH29P04c, },
#endif
#ifdef SKY_STORY
    [602 + SKY_GROUND_FILES] = { "H29P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [602 + SKY_GROUND_FILES] = { "H29P04m", &gFileH29P04m, },
#endif
    [603 + SKY_GROUND_FILES] = { "S01", &gFileS01, },
#ifdef SKY_STORY
    [604 + SKY_GROUND_FILES] = { "S02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [604 + SKY_GROUND_FILES] = { "S02", &gFileS02, },
#endif
#ifdef SKY_STORY
    [605 + SKY_GROUND_FILES] = { "S02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [605 + SKY_GROUND_FILES] = { "S02c", &gFileS02c, },
#endif
#ifdef SKY_STORY
    [606 + SKY_GROUND_FILES] = { "S02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [606 + SKY_GROUND_FILES] = { "S02m", &gFileS02m, },
#endif
#ifdef SKY_STORY
    [607 + SKY_GROUND_FILES] = { "S03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [607 + SKY_GROUND_FILES] = { "S03", &gFileS03, },
#endif
#ifdef SKY_STORY
    [608 + SKY_GROUND_FILES] = { "S03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [608 + SKY_GROUND_FILES] = { "S03c", &gFileS03c, },
#endif
#ifdef SKY_STORY
    [609 + SKY_GROUND_FILES] = { "S03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [609 + SKY_GROUND_FILES] = { "S03m", &gFileS03m, },
#endif
    [610 + SKY_GROUND_FILES] = { "S04", &gFileS04, },
    [611 + SKY_GROUND_FILES] = { "S04c", &gFileS04c, },
    [612 + SKY_GROUND_FILES] = { "S04m", &gFileS04m, },
    [613 + SKY_GROUND_FILES] = { "S05", &gFileS05, },
    [614 + SKY_GROUND_FILES] = { "S05c", &gFileS05c, },
    [615 + SKY_GROUND_FILES] = { "S05m", &gFileS05m, },
#ifdef SKY_STORY
    [616 + SKY_GROUND_FILES] = { "S06", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [616 + SKY_GROUND_FILES] = { "S06", &gFileS06, },
#endif
#ifdef SKY_STORY
    [617 + SKY_GROUND_FILES] = { "S06c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [617 + SKY_GROUND_FILES] = { "S06c", &gFileS06c, },
#endif
#ifdef SKY_STORY
    [618 + SKY_GROUND_FILES] = { "S06m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [618 + SKY_GROUND_FILES] = { "S06m", &gFileS06m, },
#endif
#ifdef SKY_STORY
    [619 + SKY_GROUND_FILES] = { "T00P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [619 + SKY_GROUND_FILES] = { "T00P01", &gFileT00P01, },
#endif
#ifdef SKY_STORY
    [620 + SKY_GROUND_FILES] = { "T00P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [620 + SKY_GROUND_FILES] = { "T00P01c", &gFileT00P01c, },
#endif
#ifdef SKY_STORY
    [621 + SKY_GROUND_FILES] = { "T00P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [621 + SKY_GROUND_FILES] = { "T00P01m", &gFileT00P01m, },
#endif
#ifdef SKY_STORY
    [622 + SKY_GROUND_FILES] = { "T01P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [622 + SKY_GROUND_FILES] = { "T01P01", &gFileT01P01, },
#endif
#ifdef SKY_STORY
    [623 + SKY_GROUND_FILES] = { "T01P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [623 + SKY_GROUND_FILES] = { "T01P011", &gFileT01P011, },
#endif
#ifdef SKY_STORY
    [624 + SKY_GROUND_FILES] = { "T01P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [624 + SKY_GROUND_FILES] = { "T01P01c", &gFileT01P01c, },
#endif
#ifdef SKY_STORY
    [625 + SKY_GROUND_FILES] = { "T01P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [625 + SKY_GROUND_FILES] = { "T01P01m", &gFileT01P01m, },
#endif
#ifdef SKY_STORY
    [626 + SKY_GROUND_FILES] = { "T01P021", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [626 + SKY_GROUND_FILES] = { "T01P021", &gFileT01P021, },
#endif
#ifdef SKY_STORY
    [627 + SKY_GROUND_FILES] = { "T01P02A", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [627 + SKY_GROUND_FILES] = { "T01P02A", &gFileT01P02A, },
#endif
#ifdef SKY_STORY
    [628 + SKY_GROUND_FILES] = { "T01P02Am", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [628 + SKY_GROUND_FILES] = { "T01P02Am", &gFileT01P02Am, },
#endif
#ifdef SKY_STORY
    [629 + SKY_GROUND_FILES] = { "T01P02B", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [629 + SKY_GROUND_FILES] = { "T01P02B", &gFileT01P02A, }, /* alias: data/map_bg/T01P02B.bpl */
#endif
#ifdef SKY_STORY
    [630 + SKY_GROUND_FILES] = { "T01P02Bm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [630 + SKY_GROUND_FILES] = { "T01P02Bm", &gFileT01P02Bm, },
#endif
#ifdef SKY_STORY
    [631 + SKY_GROUND_FILES] = { "T01P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [631 + SKY_GROUND_FILES] = { "T01P02c", &gFileT01P02c, },
#endif
#ifdef SKY_STORY
    [632 + SKY_GROUND_FILES] = { "T01P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [632 + SKY_GROUND_FILES] = { "T01P03", &gFileT01P03, },
#endif
#ifdef SKY_STORY
    [633 + SKY_GROUND_FILES] = { "T01P031", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [633 + SKY_GROUND_FILES] = { "T01P031", &gFileT01P031, },
#endif
#ifdef SKY_STORY
    [634 + SKY_GROUND_FILES] = { "T01P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [634 + SKY_GROUND_FILES] = { "T01P03c", &gFileT01P03c, },
#endif
#ifdef SKY_STORY
    [635 + SKY_GROUND_FILES] = { "T01P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [635 + SKY_GROUND_FILES] = { "T01P03m", &gFileT01P03m, },
#endif
#ifdef SKY_STORY
    [636 + SKY_GROUND_FILES] = { "T01P04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [636 + SKY_GROUND_FILES] = { "T01P04", &gFileT01P04, },
#endif
#ifdef SKY_STORY
    [637 + SKY_GROUND_FILES] = { "T01P04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [637 + SKY_GROUND_FILES] = { "T01P04c", &gFileT01P04c, },
#endif
#ifdef SKY_STORY
    [638 + SKY_GROUND_FILES] = { "T01P04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [638 + SKY_GROUND_FILES] = { "T01P04m", &gFileT01P04m, },
#endif
#ifdef SKY_STORY
    [639 + SKY_GROUND_FILES] = { "T01P05", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [639 + SKY_GROUND_FILES] = { "T01P05", &gFileT01P05, },
#endif
#ifdef SKY_STORY
    [640 + SKY_GROUND_FILES] = { "T01P051", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [640 + SKY_GROUND_FILES] = { "T01P051", &gFileT01P011, }, /* alias: data/map_bg/T01P051.bpa */
#endif
#ifdef SKY_STORY
    [641 + SKY_GROUND_FILES] = { "T01P05c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [641 + SKY_GROUND_FILES] = { "T01P05c", &gFileT01P05c, },
#endif
#ifdef SKY_STORY
    [642 + SKY_GROUND_FILES] = { "T01P05m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [642 + SKY_GROUND_FILES] = { "T01P05m", &gFileT01P05m, },
#endif
#ifdef SKY_STORY
    [643 + SKY_GROUND_FILES] = { "T01P06", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [643 + SKY_GROUND_FILES] = { "T01P06", &gFileT01P06, },
#endif
#ifdef SKY_STORY
    [644 + SKY_GROUND_FILES] = { "T01P06c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [644 + SKY_GROUND_FILES] = { "T01P06c", &gFileT01P06c, },
#endif
#ifdef SKY_STORY
    [645 + SKY_GROUND_FILES] = { "T01P06m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [645 + SKY_GROUND_FILES] = { "T01P06m", &gFileT01P06m, },
#endif
#ifdef SKY_STORY
    [646 + SKY_GROUND_FILES] = { "T01P07", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [646 + SKY_GROUND_FILES] = { "T01P07", &gFileT01P07, },
#endif
#ifdef SKY_STORY
    [647 + SKY_GROUND_FILES] = { "T01P07W", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [647 + SKY_GROUND_FILES] = { "T01P07W", &gFileT01P07W, },
#endif
#ifdef SKY_STORY
    [648 + SKY_GROUND_FILES] = { "T01P07Wc", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [648 + SKY_GROUND_FILES] = { "T01P07Wc", &gFileT01P07Wc, },
#endif
#ifdef SKY_STORY
    [649 + SKY_GROUND_FILES] = { "T01P07Wm", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [649 + SKY_GROUND_FILES] = { "T01P07Wm", &gFileT01P07Wm, },
#endif
#ifdef SKY_STORY
    [650 + SKY_GROUND_FILES] = { "T01P07c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [650 + SKY_GROUND_FILES] = { "T01P07c", &gFileT01P07c, },
#endif
#ifdef SKY_STORY
    [651 + SKY_GROUND_FILES] = { "T01P07m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [651 + SKY_GROUND_FILES] = { "T01P07m", &gFileT01P07m, },
#endif
#ifdef SKY_STORY
    [652 + SKY_GROUND_FILES] = { "T01P08", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [652 + SKY_GROUND_FILES] = { "T01P08", &gFileT01P08, },
#endif
#ifdef SKY_STORY
    [653 + SKY_GROUND_FILES] = { "T01P08c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [653 + SKY_GROUND_FILES] = { "T01P08c", &gFileT01P08c, },
#endif
#ifdef SKY_STORY
    [654 + SKY_GROUND_FILES] = { "T01P08m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [654 + SKY_GROUND_FILES] = { "T01P08m", &gFileT01P08m, },
#endif
#ifdef SKY_STORY
    [655 + SKY_GROUND_FILES] = { "W01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [655 + SKY_GROUND_FILES] = { "W01", &gFileW01, },
#endif
#ifdef SKY_STORY
    [656 + SKY_GROUND_FILES] = { "W01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [656 + SKY_GROUND_FILES] = { "W01c", &gFileW01c, },
#endif
#ifdef SKY_STORY
    [657 + SKY_GROUND_FILES] = { "W01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [657 + SKY_GROUND_FILES] = { "W01m", &gFileW01m, },
#endif
#ifdef SKY_STORY
    [658 + SKY_GROUND_FILES] = { "W03P01", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [658 + SKY_GROUND_FILES] = { "W03P01", &gFileW03P01, },
#endif
#ifdef SKY_STORY
    [659 + SKY_GROUND_FILES] = { "W03P011", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [659 + SKY_GROUND_FILES] = { "W03P011", &gFileW03P011, },
#endif
#ifdef SKY_STORY
    [660 + SKY_GROUND_FILES] = { "W03P01c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [660 + SKY_GROUND_FILES] = { "W03P01c", &gFileW03P01c, },
#endif
#ifdef SKY_STORY
    [661 + SKY_GROUND_FILES] = { "W03P01m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [661 + SKY_GROUND_FILES] = { "W03P01m", &gFileW03P01m, },
#endif
#ifdef SKY_STORY
    [662 + SKY_GROUND_FILES] = { "W03P02", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [662 + SKY_GROUND_FILES] = { "W03P02", &gFileW03P01, }, /* alias: data/map_bg/W03P02.bpl */
#endif
#ifdef SKY_STORY
    [663 + SKY_GROUND_FILES] = { "W03P021", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [663 + SKY_GROUND_FILES] = { "W03P021", &gFileW03P021, },
#endif
#ifdef SKY_STORY
    [664 + SKY_GROUND_FILES] = { "W03P02c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [664 + SKY_GROUND_FILES] = { "W03P02c", &gFileW03P01c, }, /* alias: data/map_bg_lz/W03P02c.bpc.lz */
#endif
#ifdef SKY_STORY
    [665 + SKY_GROUND_FILES] = { "W03P02m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [665 + SKY_GROUND_FILES] = { "W03P02m", &gFileW03P01m, }, /* alias: data/map_bg_lz/W03P02m.bma.lz */
#endif
#ifdef SKY_STORY
    [666 + SKY_GROUND_FILES] = { "W03P03", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [666 + SKY_GROUND_FILES] = { "W03P03", &gFileW03P01, }, /* alias: data/map_bg/W03P03.bpl */
#endif
#ifdef SKY_STORY
    [667 + SKY_GROUND_FILES] = { "W03P031", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [667 + SKY_GROUND_FILES] = { "W03P031", &gFileW03P031, },
#endif
#ifdef SKY_STORY
    [668 + SKY_GROUND_FILES] = { "W03P03c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [668 + SKY_GROUND_FILES] = { "W03P03c", &gFileW03P03c, },
#endif
#ifdef SKY_STORY
    [669 + SKY_GROUND_FILES] = { "W03P03m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [669 + SKY_GROUND_FILES] = { "W03P03m", &gFileW03P03m, },
#endif
#ifdef SKY_STORY
    [670 + SKY_GROUND_FILES] = { "W04", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [670 + SKY_GROUND_FILES] = { "W04", &gFileW04, },
#endif
#ifdef SKY_STORY
    [671 + SKY_GROUND_FILES] = { "W041", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [671 + SKY_GROUND_FILES] = { "W041", &gFileW041, },
#endif
#ifdef SKY_STORY
    [672 + SKY_GROUND_FILES] = { "W04c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [672 + SKY_GROUND_FILES] = { "W04c", &gFileW04c, },
#endif
#ifdef SKY_STORY
    [673 + SKY_GROUND_FILES] = { "W04m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [673 + SKY_GROUND_FILES] = { "W04m", &gFileW04m, },
#endif
#ifdef SKY_STORY
    [674 + SKY_GROUND_FILES] = { "W05", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [674 + SKY_GROUND_FILES] = { "W05", &gFileW05, },
#endif
#ifdef SKY_STORY
    [675 + SKY_GROUND_FILES] = { "W05c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [675 + SKY_GROUND_FILES] = { "W05c", &gFileW05c, },
#endif
#ifdef SKY_STORY
    [676 + SKY_GROUND_FILES] = { "W05m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [676 + SKY_GROUND_FILES] = { "W05m", &gFileW05m, },
#endif
#ifdef SKY_STORY
    [677 + SKY_GROUND_FILES] = { "W06", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [677 + SKY_GROUND_FILES] = { "W06", &gFileW06, },
#endif
#ifdef SKY_STORY
    [678 + SKY_GROUND_FILES] = { "W06c", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [678 + SKY_GROUND_FILES] = { "W06c", &gFileW06c, },
#endif
#ifdef SKY_STORY
    [679 + SKY_GROUND_FILES] = { "W06m", &gFileED0111A, }, /* sky: Red story file not linked */
#else
    [679 + SKY_GROUND_FILES] = { "W06m", &gFileW06m, },
#endif
};
