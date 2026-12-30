// 41343131_finalterm_claw
#include <stdio.h>
#include <stdlib.h>
#include "NUC1xx.h"
#include "DrvADC.h"
// !!!@IMPORTANT need to add "NUC100SeriesBSP_V1.05.002/NuvotomPlatform_Keil/src/Driver/DrcADC.c" to "Library files"
#include "Driver\DrvSYS.h"
#include "Driver\DrvGPIO.h"
#include "LCD_Driver.h"
#include "Seven_Segment.h"

#define TICK_MAX 2000

#define ULL unsigned long long
#define DELAY(x) DrvSYS_Delay(x)
// #define ms(t) (1000*(t))
#define IS_BUTTON_PRESS (!DrvGPIO_GetBit(E_GPB, 15))

#define RGB_BLUE 12
#define RGB_RED 14
#define RGB_GREEN 13

#define BUZZER 11

/*
 * Node_t
 * @param {MAX_NODES}   define numbers of max pool items
 * @class {Node_t}      Node class
 * @static {NODE_pool}  pool of all nodes
 * @static {NODE_free_list} all free-use nodes' head
 * @function {NODE_malloc}   new a virtual mem
 * @function {NODE_free}     free a virtual mem
 */
#define MAX_NODES 64
typedef struct Node
{
  int x, y;
  struct Node *next;
  struct Node *prev;
} Node_t;
static Node_t NODE_pool[MAX_NODES];
static Node_t *NODE_free_list = NULL;
void NODE_pool_ini(void)
{
  int i;
  for (i = 0; i < MAX_NODES - 1; ++i)
  {
    NODE_pool[i].next = &NODE_pool[i + 1];
    NODE_pool[i + 1].prev = NULL; //&NODE_pool[i];
  }
  NODE_pool[MAX_NODES - 1].next = NULL;
  NODE_pool[0].prev = NULL;
  NODE_free_list = &NODE_pool[0];
}
Node_t *NODE_malloc(void)
{
  Node_t *n;
  if (NODE_free_list == NULL)
    return NULL;
  n = NODE_free_list;
  NODE_free_list = NODE_free_list->next;
  n->prev = n->next = NULL;
  if (NODE_free_list != NULL)
    NODE_free_list->prev = NULL;
  return n;
}
void NODE_free(Node_t *node)
{
  if (node == NULL)
    return;
  node->next = NODE_free_list;
  // NODE_free_list->prev = node;
  NODE_free_list = node;
}

/*
## ?? THIS IS A FALSE TABLE / FROM PPT / **SHOULD NOT TRUST**
| GPE | S | fake | real | &t | hex |
| 0 | 1 | A | g | 1 | |
| 1 | 2 | B | f | 2 | |
| 2 | 3 | C | a | 4 | |
| 3 | 4 | D | b | 8 | |
| 4 | 5 | E | e | 16 | 0x10 |
| 5 | 6 | F | d | 32 | 0x20 |
| 6 | 7 | G | c | 64 | 0x40 |
| 7 | 8 | H | p | 128 | 0x80 |

REAL REAL
1   : c : >>0
2   : p : >>1
4   : f : >>2
8   : a : >>3
16  : b : >>4
32  : d : >>5
64  : e : >>6
128 : g : >>7
255' 253'

REAL REAL
* --a-- *
|       |
f       b
|       |
* --g-- *
|       |
e       c
|       |
* --d-- p

3210.
*/

const unsigned char SEG_num[16] = {
    0x7D, // 0
    0x11, // 1
    0xF8, // 2
    0xB9, // 3
    0x95, // 4
    0xAD, // 5
    0xED, // 6
    0x19, // 7
    0xFD, // 8
    0xBD, // 9

    0xDD, // A
    0xE5, // B
    0x6C, // C
    0xF1, // D
    0xEC, // E
    0xCC, // F
};
// DO NOT USE #FAKE by PPT
/*
int SEG_num_FUCK[] = {
  0x82, // 0
  0xEE, // 1
  0x07, // 2
  0x46, // 3
  0x6A, // 4
  0x52, // 5
  0x12, // 6
  0xE6, // 7
  0x02, // 8
  0x62, // 9
};
*/
// seg >3210>
void SEG_on(int n, int seg)
{
  int i;
  int t = 0x01;
  for (i = 0; i < 4; ++i)
  {
    DrvGPIO_ClrBit(E_GPC, (i + 4));
  }
  DrvGPIO_SetBit(E_GPC, seg + 4);

  for (i = 0; i < 8; ++i, t *= 2)
  {
    if (SEG_num[n] & t)
      DrvGPIO_ClrBit(E_GPE, i);
    else
      DrvGPIO_SetBit(E_GPE, i);
  }
};
void SEG_on_raw(int data, int seg)
{
  int i;
  int t = 0x01;
  for (i = 0; i < 4; ++i)
  {
    DrvGPIO_ClrBit(E_GPC, (i + 4));
  }
  DrvGPIO_SetBit(E_GPC, seg + 4);

  for (i = 0; i < 8; ++i, t *= 2)
  {
    if (data & t)
      DrvGPIO_ClrBit(E_GPE, i);
    else
      DrvGPIO_SetBit(E_GPE, i);
  }
};
void SEG_off()
{
  int i;
  for (i = 0; i < 4; ++i)
  {
    DrvGPIO_ClrBit(E_GPC, (i + 4));
  }
};

// This function made by AI(Gemini Hydrogen) at 2026 12/09
uint32_t Get_Simple_Random_Seed(void)
{
  uint32_t seed = 0;
  int32_t adc_val = 0;
  int i;

  // 1. 初始化 ADC：單端輸入、單次轉換模式、開啟 Channel 7 (板載可變電阻 VR1)、時脈除頻
  DrvADC_Open(ADC_SINGLE_END, ADC_SINGLE_OP, 0x80, INTERNAL_HCLK, 1);

  // 2. 連續採樣 32 次，取最低位元 (LSB) 組成 32-bit 種子
  for (i = 0; i < 32; i++)
  {
    DrvADC_StartConvert();
    while (DrvADC_IsConversionDone() == FALSE)
      ; // 等待轉換完成

    adc_val = DrvADC_GetConversionData(7); // 讀取 Channel 7 數值
    seed = (seed << 1) | (adc_val & 0x01); // 取出最後 1 bit
  }

  DrvADC_Close(); // 用完關閉 ADC，避免影響其他周邊
  return seed;
}

// LCD | 128x64 px
// x = H
// y = W

static unsigned char LCD_Buffer[8][132] = {0};
void clr_all_pannal_safe(void)
{
  unsigned char page, col;
  for (page = 0; page < 8; page++)
  {
    for (col = 0; col < 132; col++)
    {
      LCD_Buffer[page][col] = 0x00;
      SetPACA(page, col);
      WriteData(0x00);
    }
  }
}
// 4x4
// x: 0~15 H
// y: 0~31 W
void LCD_write_4x4_safe(unsigned char x, unsigned char y, const unsigned char *bitmap)
{
  int i;
  unsigned char page = x / 2;
  unsigned char is_lower = x % 2;
  unsigned char col;

  if (x > 15 || y > 31)
    return;

  for (i = 0; i < 4; i++)
  {
    col = 129 - (y * 4) - i;

    if (is_lower)
    {
      // keep top (0x0F), update bottom (top 4 bits)
      LCD_Buffer[page][col] = (LCD_Buffer[page][col] & 0x0F) | ((bitmap[i] & 0x0F) << 4);
    }
    else
    {
      // keep bottom (0xF0), update bottom (bottom 4 bits)
      LCD_Buffer[page][col] = (LCD_Buffer[page][col] & 0xF0) | (bitmap[i] & 0x0F);
    }

    SetPACA(page, col);
    WriteData(LCD_Buffer[page][col]);
  }
}
// 8x8
// x: 0~7  H
// y: 0~15 W
void LCD_write_8x8(unsigned char x, unsigned char y, const unsigned char *bitmap)
{
  int i;
  if (x > 7 || y > 15)
    return;

  for (i = 0; i < 8; i++)
  {
    SetPACA(x, (129 - (y * 8) - i));
    WriteData(bitmap[i]);
  }
}
// 8x16
// x: 0~3  H
// y: 0~15 W
void LCD_write_8x16(unsigned char x, unsigned char y, const unsigned char *bitmap)
{
  int i;
  if (x > 3 || y > 15)
    return;
  // 寫入上半部 (8 pixels 高)
  for (i = 0; i < 8; i++)
  {
    SetPACA((x * 2), (129 - (y * 8) - i));
    WriteData(bitmap[i]);
  }
  // 寫入下半部 (8 pixels 高)
  for (i = 0; i < 8; i++)
  {
    SetPACA((x * 2) + 1, (129 - (y * 8) - i));
    WriteData(bitmap[i + 8]);
  }
}
// 16x16
// x: 0~3 H
// y: 0~7 W
void LCD_write_16x16(unsigned char x, unsigned char y, const unsigned char *bitmap)
{
  int i;
  // 防呆保護，避免超出 4x8 大格子邊界
  if (x > 3 || y > 7)
    return;

  // 上半部 16x8
  for (i = 0; i < 16; i++)
  {
    SetPACA((x * 2), (129 - (y * 16) - i));
    WriteData(bitmap[i]);
  }
  // 下半部 16x8
  for (i = 0; i < 16; i++)
  {
    SetPACA((x * 2) + 1, (129 - (y * 16) - i));
    WriteData(bitmap[i + 16]);
  }
}

// 8*16 restrict
// NONE

// 16*16 restrict | will be deleted
void LCD_write_16x16_restrict(unsigned char x, unsigned char y, const unsigned char *bitmap)
{
  int i;
  // 上半部 16x8
  for (i = 0; i < 16; i++)
  {
    SetPACA((x * 2), (129 - (y * 8) - i));
    WriteData(bitmap[i]);
  }
  // 下半部 16x8
  for (i = 0; i < 16; i++)
  {
    SetPACA((x * 2) + 1, (129 - (y * 8) - i));
    WriteData(bitmap[i + 16]);
  }
}

const unsigned char ARRHEX_ICON_8x16[4][16] = {
    // TIE flight
    {0x04, 0x82, 0xC2, 0x7F, 0x3F, 0x42, 0x82, 0x04,
     0x20, 0x41, 0x43, 0xFE, 0xFC, 0x42, 0x41, 0x20},
    // Box
    {0x00, 0xC0, 0x20, 0x90, 0x90, 0x20, 0xC0, 0x00,
     0x00, 0x07, 0x08, 0x09, 0x09, 0x08, 0x07, 0x00},
    // Ghast
    {0x00, 0x3C, 0x42, 0x92, 0x8A, 0x42, 0x3C, 0x00,
     0x40, 0x84, 0x44, 0x2B, 0x17, 0x68, 0x84, 0x42},
    // claw
    {0x01, 0xE1, 0x71, 0x3F, 0x3F, 0x71, 0xE1, 0x01,
      0x0F, 0x10, 0x20, 0x00, 0x00, 0x20, 0x10, 0x0F}
};

// LCD full-16x16
const unsigned char ARRHEX_ICON_16x16[3][32] = {
    //: ICON_EMPTY
    {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    //: ICON_FULL
    {
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    //: GAME ROLE
    {
        0x1C, 0x20, 0x25, 0x29, 0x21, 0x7E, 0xE0, 0xC0,
        0xC0, 0xE0, 0x7E, 0x21, 0x29, 0x25, 0x20, 0x1C,
        0x38, 0x04, 0xA4, 0x94, 0x84, 0x7E, 0x07, 0x03,
        0x03, 0x07, 0x7E, 0x84, 0x94, 0xA4, 0x04, 0x38}};

const unsigned char ARRHEX_CCHAR_16x16[9][32] = {
    // 虎
    {
        0x00, 0x00, 0x00, 0x00, 0xE0, 0x10, 0x90, 0xD0,
        0x9E, 0x94, 0x14, 0x20, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x38, 0x07, 0x00, 0x40, 0x38, 0x01,
        0x02, 0x3A, 0x40, 0x40, 0x20, 0x00, 0x00, 0x00},
    // 科
    {
        0x00, 0x00, 0xA0, 0x90, 0xF8, 0x84, 0x80, 0x00,
        0x00, 0x10, 0x20, 0x00, 0xFC, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x0C, 0x02, 0x7F, 0x02, 0x04, 0x08,
        0x00, 0x09, 0x0A, 0x08, 0x7F, 0x08, 0x08, 0x00},
    // 大
    {
        0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0x10, 0x90,
        0x7C, 0x90, 0x10, 0x10, 0x10, 0x10, 0x10, 0x00,
        0x00, 0x00, 0x10, 0x08, 0x04, 0x02, 0x01, 0x00,
        0x00, 0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x00},
    // 資
    {
        0x00, 0x00, 0x10, 0x14, 0x14, 0x94, 0x90, 0x80,
        0xA4, 0x92, 0x8B, 0x96, 0x22, 0x0A, 0x06, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xAA, 0x6A,
        0x2A, 0x6A, 0xAA, 0x3F, 0x00, 0x00, 0x00, 0x00},
    // 工
    {
        0x00, 0x00, 0x00, 0x18, 0x18, 0x18, 0x18, 0xF8,
        0xF8, 0x18, 0x18, 0x18, 0x18, 0x00, 0x00, 0x00,
        0x00, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x1F,
        0x1F, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00},
    // 系
    {
        0x00, 0x00, 0x00, 0x00, 0x10, 0xC8, 0x24, 0x92,
        0x48, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x20, 0x12, 0x05, 0x24,
        0x7C, 0x04, 0x13, 0x24, 0x08, 0x00, 0x00, 0x00},
    // 陳
    {
        0x00, 0x00, 0xFC, 0x92, 0x92, 0x6C, 0x00, 0xE0,
        0x54, 0x54, 0xFE, 0x54, 0x54, 0xE0, 0x00, 0x00,
        0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0x00, 0x20,
        0x11, 0x09, 0x3F, 0x09, 0x11, 0x20, 0x00, 0x00},
    // 宥
    {
        0x00, 0x30, 0x08, 0x48, 0x48, 0x48, 0xCC, 0x6A,
        0x48, 0x48, 0x48, 0x48, 0x08, 0x28, 0x10, 0x00,
        0x00, 0x00, 0x00, 0x04, 0x82, 0x7D, 0x2A, 0x2A,
        0x2A, 0xAA, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00},
    // 儒
    {
        0x00, 0x20, 0x10, 0xF8, 0x04, 0x00, 0xE0, 0x14,
        0xD4, 0x14, 0xFC, 0x14, 0xD4, 0x14, 0xE0, 0x00,
        0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x70, 0x0A,
        0x4A, 0x3A, 0x0E, 0x7A, 0x0A, 0x4A, 0x30, 0x00}};

const unsigned char ARRHEX_ICON_4x4[2][4] = {
    // apple
    {0x0F, 0x09, 0x09, 0x0F},
    // body normal
    {0x06, 0x0F, 0x0F, 0x06},
};

// LCD set bit full black 128x64
// This function made by AI(Gemini Hydrogen) at 2026 12/16
void set_all_pannal(void)
{
  unsigned char page, col;
  for (page = 0; page < 8; page++)
  {
    for (col = 2; col < 130; col++)
    {
      SetPACA(page, col);
      WriteData(0xFF);
    }
  }
}

// reset
void reset()
{
  // turn off all
  DrvGPIO_SetBit(E_GPB, BUZZER);
  DrvGPIO_SetBit(E_GPC, 12);
  DrvGPIO_SetBit(E_GPC, 13);
  DrvGPIO_SetBit(E_GPC, 14);
  DrvGPIO_SetBit(E_GPC, 15);
  DrvGPIO_SetBit(E_GPA, RGB_BLUE);
  DrvGPIO_SetBit(E_GPA, RGB_RED);
  DrvGPIO_SetBit(E_GPA, RGB_GREEN);
};

// REAL DELAY
void delay(int ms)
{
  int i;
  for (i = 0; i < ms; ++i)
  {
    DELAY(1000);
  }
};

/**
 * delay_pro
 * @returns {int 1|0}
 * - 1 meaning end by a button pressed;
 * - 0 meaning end by the time's up;
 */
int delay_pro(int ms)
{
  while (ms--)
  {
    if (!DrvGPIO_GetBit(E_GPB, 15))
    {
      reset();
      delay(40); // debouncing
      // until
      while (!DrvGPIO_GetBit(E_GPB, 15))
        delay(1);
      return 1;
    }
    delay(1);
  }
  return 0;
};

// init
void Init_PINs()
{
  int i = 0;
  // Buzzer
  DrvGPIO_Open(E_GPB, BUZZER, E_IO_OUTPUT);
  // LED
  DrvGPIO_Open(E_GPC, 12, E_IO_OUTPUT);
  DrvGPIO_Open(E_GPC, 13, E_IO_OUTPUT);
  DrvGPIO_Open(E_GPC, 14, E_IO_OUTPUT);
  DrvGPIO_Open(E_GPC, 15, E_IO_OUTPUT);

  // RGB LED
  DrvGPIO_Open(E_GPA, RGB_RED, E_IO_OUTPUT);
  DrvGPIO_Open(E_GPA, RGB_BLUE, E_IO_OUTPUT);
  DrvGPIO_Open(E_GPA, RGB_GREEN, E_IO_OUTPUT);

  // SW button
  DrvGPIO_Open(E_GPB, 15, E_IO_INPUT);

  // 7SEG
  for (i = 4; i <= 7; i++)
  {
    DrvGPIO_Open(E_GPC, i, E_IO_OUTPUT);
  }
  // 7-Segment Segment Control Pins (GPE0 ~ GPE7)
  for (i = 0; i <= 7; i++)
  {
    DrvGPIO_Open(E_GPE, i, E_IO_OUTPUT);
  }

  // reset
  reset();
}

void LED_4(int i)
{
  DrvGPIO_SetBit(E_GPC, 12);
  DrvGPIO_SetBit(E_GPC, 13);
  DrvGPIO_SetBit(E_GPC, 14);
  DrvGPIO_SetBit(E_GPC, 15);

  if (i == 0)
    DrvGPIO_ClrBit(E_GPC, 12);
  else if (i == 1)
    DrvGPIO_ClrBit(E_GPC, 13);
  else if (i == 2)
    DrvGPIO_ClrBit(E_GPC, 14);
  else if (i == 3)
    DrvGPIO_ClrBit(E_GPC, 15);
}

void LED_hex(int i)
{
  DrvGPIO_SetBit(E_GPC, 12);
  DrvGPIO_SetBit(E_GPC, 13);
  DrvGPIO_SetBit(E_GPC, 14);
  DrvGPIO_SetBit(E_GPC, 15);

  if (i & 0x01)
    DrvGPIO_ClrBit(E_GPC, 15);
  if (i & 0x02)
    DrvGPIO_ClrBit(E_GPC, 14);
  if (i & 0x04)
    DrvGPIO_ClrBit(E_GPC, 13);
  if (i & 0x08)
    DrvGPIO_ClrBit(E_GPC, 12);
}

/* // Key Pad
GPA_*
O 2 1 0
3 s s s
4 s s s
5 s s s
---- ----
function(x,y)
O 0 1 2 x
0 s s s
1 s s s
2 s s s
y
*/
int is_key_press(int x, int y)
{
  static const int xt[] = {2, 1, 0};
  static const int yt[] = {3, 4, 5};
  int i = 0;
  for (i = 0; i < 3; ++i)
  {
    DrvGPIO_SetBit(E_GPA, xt[i]);
  }
  DrvGPIO_ClrBit(E_GPA, xt[x]);
  return (DrvGPIO_GetBit(E_GPA, yt[y]) == 0);
};

#define GREEN 0x03
#define RED 0x05
#define BLUE 0x06
#define NONE 0x07
#define YELLOW 0x01
#define WHITE 0x00

/**
 * RGB_LED(state);
 * 0x01 YELLOW
 * 0X07 NONE
 * 0x06 BLUE
 * 0x05 RED
 * 0x03 GREEN
 */
void RGB_LED(int i)
{
  if (i & 0x01)
    DrvGPIO_SetBit(E_GPA, RGB_BLUE); // off
  else
    DrvGPIO_ClrBit(E_GPA, RGB_BLUE); // on

  if (i & 0x02)
    DrvGPIO_SetBit(E_GPA, RGB_RED);
  else
    DrvGPIO_ClrBit(E_GPA, RGB_RED);

  if (i & 0x04)
    DrvGPIO_SetBit(E_GPA, RGB_GREEN);
  else
    DrvGPIO_ClrBit(E_GPA, RGB_GREEN);
}

// play music-1
void sing()
{
  int i = 0;   // use for cheap-timer
  int t = 0;   // use for cheap-timer
  int t_s = 0; // user for cheap-timer
  int state = 0;
  const int song[] = {5, 5, 5, 5, 1, 1, 1, 1, 1, 6, 1, 1, 1, 1, 1, 1, 1, 6, 1, 1, 1, 3};

  for (i = 0; i < 22; ++i)
  {
    if (state)
    {
      // off
      DrvGPIO_SetBit(E_GPB, BUZZER);
      RGB_LED(RED);
    }
    else
    {
      // on
      DrvGPIO_ClrBit(E_GPB, BUZZER);
      RGB_LED(GREEN);
    }
    // delay
    for (t = 0; t < song[i]; ++t)
    {
      for (t_s = 0; t_s < 80; ++t_s)
      {
        if (!DrvGPIO_GetBit(E_GPB, 15))
        {
          reset();
          delay(40);
          while (!DrvGPIO_GetBit(E_GPB, 15))
            delay(1);
          return;
        }
        delay(1);
      }
    }
    state = !state;
  }

  // end song
  reset();
  for (i = 0; i < 3; ++i)
  {
    RGB_LED(WHITE);
    if (delay_pro(500))
      return;
    RGB_LED(NONE);
    if (delay_pro(500))
      return;
  }
};

volatile uint32_t bounce_counter = 0;
volatile uint8_t measuring_flag = 0;
// for button bouncing counting
void GPIOAB_INT_CallBack(uint32_t GPA_IntStatus, uint32_t GPB_IntStatus)
{
  if (measuring_flag)
  {
    bounce_counter++;
  }
}

// n data, t ticks
void seg7_ms(int n, int t)
{
  int i;
  int num;
  int s = (t % 5);                     // 0~4
  int dp = ((t % 1000) > 500) || (!n); // 500ms / 0/1
  if (s >= 4)
    return; // 0 1 2 3 only

  for (i = 0; i <= s; ++i)
  {
    n /= 10;
    num = (n % 10);
  }
  SEG_on_raw((SEG_num[num] | ((dp && (s == 2)) ? 0x02 : 0x00)), s);
};

/*
 * tick SEG |
 * + with sign
 * + auto tick
 */
void seg_show_num(int n, int t)
{
  int data[4] = {0, 0, 0, 0}; // i:0123<->d:3210
  int max_digital = 0;
  int i;
  int num;
  int tn = n;
  int s = (t % 5); // 0~4  // digital
  // int dp = ((t % 1000) > 500) || (!n); // 500ms / 0/1
  int sign = (n < 0);
  if (sign)
    tn = -tn;
  for (i = 0; i < 4; ++i)
  {
    data[i] = (tn % 10);
    if (data[i])
      max_digital = i;
    tn /= 10;
  }
  if (s >= 4) // render tick checking
    return;   // 0 1 2 3 only

  if (max_digital < s)
  {
    if (sign && (max_digital + 1 == s))
      SEG_on_raw(0x80, s);
  }
  else
  {
    SEG_on(data[s], s);
  }
};
/*
 * tick SEG |
 * + custom char every digital
 * + auto tick
 */
void seg_show_custom(int* data, int t)
{
  int i;
  int s = (t % 5); // 0~4  // digital
  if (s >= 4) // render tick checking
    return;   // 0 1 2 3 only
  SEG_on_raw(data[s], s);
};

// return 1~4 4>3>2>1
int scanKey4()
{
  if (is_key_press(1, 1))
    return 4;
  if (is_key_press(0, 1))
    return 3;
  if (is_key_press(1, 0))
    return 2;
  if (is_key_press(0, 0))
    return 1;
  return 0;
};

/* return 1~9 9>8>7>...>2>1
|________.
|> 7 8 9 |
|> 4 5 6 |
|> 1 2 3 |
|--------*
*/
int scanKey9()
{
  if (is_key_press(2, 0))
    return 9;
  if (is_key_press(1, 0))
    return 8;
  if (is_key_press(0, 0))
    return 7;
  if (is_key_press(2, 1))
    return 6;
  if (is_key_press(1, 1))
    return 5;
  if (is_key_press(0, 1))
    return 4;
  if (is_key_press(2, 2))
    return 3;
  if (is_key_press(1, 2))
    return 2;
  if (is_key_press(0, 2))
    return 1;
  return 0;
};

void seg7_4m_wreset(int t, int next_state, int reset)
{
  static int state = 0;
  int st = state;
  int num;
  int s = t % 5;
  int i = 0;
  if (next_state)
  {
    state *= 10;         // Shift
    state += next_state; // LSB (Least Significant  Bit)
    state %= 10000;      // keep 4 bits
  };
  if (reset)
    state = 0;
  if (!state)
  {
    // SEG_off();
    SEG_on_raw(0x20, s);
    return;
  }

  if (s >= 4)
    return; // 0 1 2 3
  for (i; i <= s; ++i)
  {
    num = st % 10;
    st /= 10;
    if (num)
    {
      SEG_on(num, i);
    }
  }
};

// next_state allow 0
void seg7_4m_wreset_16(int t, int next_state, int push_state, int hex_mode, int reset)
{
  static int state = 0;
  int st;
  int num;
  int s = t % 5;
  int i = 0;
  if (reset)
    state = 0;
  st = state;
  if (push_state && (state < 1000))
  {
    state *= 10;           // Shift
    if (next_state)        // LSB (Least Significant  Bit)
      state += next_state; // not 0
    state %= 10000;        // keep 4 bits
  };
  if (!st)
  {
    SEG_on(0, 0);
    // SEG_off();
    // SEG_on_raw(0x20, s);
    return;
  }

  if (s >= 4)
    return; // 0 1 2 3
  if (hex_mode)
  {
    // in bin, get 4bits === 0000 1111 0000 => 1111
    num = (st >> (4 * s)) & 0x0F;
    if (!num && !(st >> (4 * (s + 1))))
      return;
    SEG_on(num, s);
  }
  else
  {
    for (i; i <= s; ++i)
    {
      num = st % 10;
      st /= 10;
    }
    if (!num && !st)
      return;
    SEG_on(num, s);
  }
  /*
  for(i; i <= s; ++i) {
    if (hex_mode) {
      // in bin, get 4bits === 0000 1111 0000 => 1111
      num = (st >> (4*i)) & 0x0F;
      // if (num > 0) {
        SEG_on(num, i);
        // }
    } else {
        num = st % 10;
        st /= 10;
        SEG_on(num, i);
    }
  }
  */
};

const unsigned char GGG_num[] = {8, 128, 32};
void guyguy_game_tick(int t_ms, int x_offset, int y_offset)
{
  static int x = 0;
  static int y = 0;
  int hit = 0;
  x += x_offset;
  y += y_offset;
  // if (last_ms + 200 < t_ms) DrvGPIO_SetBit(E_GPB, BUZZER);
  if ((x < 0) || (y < 0) || (x > 3) || (y > 2))
    hit = 1;
  if (x < 0)
    x = 0;
  if (x > 3)
    x = 3;
  if (y < 0)
    y = 0;
  if (y > 2)
    y = 2;
  if (hit)
  {
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(100);
    DrvGPIO_SetBit(E_GPB, BUZZER);
  }

  SEG_on_raw(GGG_num[y], x);
};

void chess_render(int state, int *state_last)
{
  int i, j;
  if (state != *state_last)
  {
    switch (state)
    {
    case 0:
    case 2:
      for (i = 0; i < 4; ++i)
      {
        for (j = 0; j < 8; ++j)
        {
          LCD_write_16x16(i, j, ARRHEX_ICON_16x16[(state ? 0 : 1)]);
        }
      }
      break;

    case 1:
      for (i = 0; i < 32; ++i)
      {
        int x = i / 8;
        int y = i % 8;
        LCD_write_16x16(x, y, ARRHEX_ICON_16x16[(x + y + 1) % 2]);
      }
      break;

    default:
      break;
    }
    *state_last = state;
  }
}

// t_ms no features
void booguy_game_tick(int t_ms, int h_offset, int w_offset)
{
  static int h = 0; // 0-3
  static int w = 0; // 0-15
  h += h_offset;
  w += w_offset;
  if (h < 0 || h > 3 || w < 0 || w > 15)
  {
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(80);
    DrvGPIO_SetBit(E_GPB, BUZZER);
    if (h < 0)
      h = 0;
    if (h > 3)
      h = 3;
    if (w < 0)
      w = 0;
    if (w > 15)
      w = 15;
  }
  clr_all_pannal();
  LCD_write_8x16(h, w, ARRHEX_ICON_8x16[0]);
}

void lala_game_tick(int *t_ms)
{
  static int score = 0, state = 0; // 0:begin 1:ticking 2:end
  static int player_pos_x = 0, player_pos_y = 0;
  static int ghast_pos_x = 0, ghast_pos_y = 0;
  static int data[4][16] = {0};
  static int boxes_count = 0;
  static int ghast_timer = 0;
  static int last_ticker = 0;
  static int ddddd = 1;
  int key_state = scanKey9();
  int i, j, a, b;

  // "dumbest" victory music
  if (state == 2)
  {
    ddddd *= -1;
    if (ddddd > 0)
      DrvGPIO_ClrBit(E_GPB, BUZZER);
    else
      DrvGPIO_SetBit(E_GPB, BUZZER);
    delay(80);
  }

  // init
  if (!state)
  {
    state = 1;
    // create boxes for 3
    boxes_count = 3;
    for (i = 0; i < 3; ++i)
    {
      do
      {
        a = rand() % 4;
        b = rand() % 16;
      } while ((!(a || b)) || data[a][b]);
      data[a][b] = 1;
    }

    // ghast pos
    ghast_pos_x = 3;
    ghast_pos_y = 15;
  }

  // key in
  if (key_state)
  {
    switch (key_state)
    {
    case 8: // up
      player_pos_x -= 1;
      break;
    case 2: // down
      player_pos_x += 1;
      break;
    case 4: // left
      player_pos_y -= 1;
      break;
    case 6: // right
      player_pos_y += 1;
      break;
    default:
      // booguy_game_tick(t_s, 0, 0);
      break;
    }
    delay(10);
    while (key_state == scanKey9())
    {
      // key-lock blocking problem
      delay(1);
      if (++*t_ms >= TICK_MAX)
        *t_ms = 0;
      // sync render SEG
      seg_show_num(score, *t_ms);
    }
  }

  // game logic
  // player pos fix
  if ((player_pos_x < 0) || (player_pos_y < 0) || (player_pos_x >= 4) || (player_pos_y >= 16))
  {
    if (player_pos_x < 0)
      player_pos_x = 0;
    if (player_pos_x >= 4)
      player_pos_x = 3;
    if (player_pos_y < 0)
      player_pos_y = 0;
    if (player_pos_y >= 16)
      player_pos_y = 15;
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(80);
    DrvGPIO_SetBit(E_GPB, BUZZER);
  }
  // player hit box
  if (data[player_pos_x][player_pos_y])
  {
    data[player_pos_x][player_pos_y] = 0;
    boxes_count -= 1;
    score += 1;
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(80);
    DrvGPIO_SetBit(E_GPB, BUZZER);
    if (!boxes_count)
    {
      state = 2;
    }
  }

  // ghast
  a = abs(ghast_pos_x - player_pos_x);
  b = abs(ghast_pos_y - player_pos_y);
  if ((state != 2) && !(a || b))
  {
    // hit player
    score -= 1;
    player_pos_x = 0;
    player_pos_y = 0;
    ghast_pos_x = 3;
    ghast_pos_y = 15;

    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(80);
    DrvGPIO_SetBit(E_GPB, BUZZER);
    delay(40);
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(100);
    DrvGPIO_SetBit(E_GPB, BUZZER);
  }
  // ghast behavior
  if ((state != 2) && (++ghast_timer >= 1000))
  { // move
    ghast_timer = 0;
    if (a > b)
    { // the farther, the higher priority
      // x
      ghast_pos_x += ((ghast_pos_x > player_pos_x) ? -1 : 1);
    }
    else
    {
      // b
      ghast_pos_y += ((ghast_pos_y > player_pos_y) ? -1 : 1);
    }

    // detect boxes whether be hitting
    if (data[ghast_pos_x][ghast_pos_y])
    {
      data[ghast_pos_x][ghast_pos_y] = 0;
      do
      {
        a = rand() % 4;
        b = rand() % 16;
      } while ((!(a || b)) || data[a][b] || ((a == ghast_pos_x) && (b == ghast_pos_y)));
      data[a][b] = 1;
    }
  }

  if (last_ticker > *t_ms)
    last_ticker = *t_ms;
  if (((*t_ms - last_ticker) >= 100))
  {
    last_ticker = *t_ms;
    // render prepare
    clr_all_pannal();
    // render boxes
    for (i = 0; i < 4; ++i)
    {
      for (j = 0; j < 16; ++j)
      {
        if (data[i][j])
        {
          LCD_write_8x16(i, j, ARRHEX_ICON_8x16[1]);
        }
      }
    }
    // render player
    LCD_write_8x16(player_pos_x, player_pos_y, ARRHEX_ICON_8x16[0]);
    if ((state != 2))
      LCD_write_8x16(ghast_pos_x, ghast_pos_y, ARRHEX_ICON_8x16[2]);
  }
  // render SEG
  seg_show_num(score, *t_ms);
}

void sie_game_tick(int *t_ms)
{
  // 1 tick === 1 ms
  static int score = 0, state = 0;
  static int speed_ticks = 1000;
  static int move_state = 0; // 0v 1< 2> 3^
  static Node_t *head_pos = NULL;
  static Node_t *tail_pos = NULL;
  static int apple_x, apple_y;
  static int next_x, next_y;
  static int last_ticker = 0;
  static int last_move_ticker = 0;
  int key_state = scanKey9();
  int is_dead = 0;
  int a, b, c;
  Node_t *n_ptr;
  char str[16];
  // 16x32

  // init
  if (state == 0)
  {
    speed_ticks = 1000;
    move_state = 0;
    score = 0;
    is_dead = 0;
    state = 1;

    tail_pos = head_pos = NODE_malloc();
    head_pos->x = head_pos->y = 0;
    apple_x = (rand() % 15) + 1;
    apple_y = (rand() % 31) + 1;
  }

  // tick
  if (state == 1)
  {
    // read move state
    switch (key_state)
    {
    case 2:
    case 4:
    case 6:
    case 8:
      move_state = key_state / 2 - 1;
      break;

    default:
      break;
    }
    if (++last_move_ticker > speed_ticks)
    // move tick
    {
      last_move_ticker = 0;
      if ((speed_ticks -= 100) < 200) speed_ticks = 200;

      // move
      // check wall
      switch (move_state)
      {
      case 0: // v
        if (head_pos->x >= 15)
          is_dead = 1;
        next_x = head_pos->x + 1;
        next_y = head_pos->y;
        break;
      case 1: // <
        if (head_pos->y == 0)
          is_dead = 1;
        next_x = head_pos->x;
        next_y = head_pos->y - 1;
        break;
      case 2: // >
        if (head_pos->y >= 31)
          is_dead = 1;
        next_x = head_pos->x;
        next_y = head_pos->y + 1;
        break;
      case 3: // ^
        if (head_pos->x == 0)
          is_dead = 1;
        next_x = head_pos->x - 1;
        next_y = head_pos->y;
        break;

      default:
        break;
      }

      // check body
      n_ptr = head_pos;
      while (!is_dead && (n_ptr != NULL))
      {
        if ((n_ptr->x == next_x) && (n_ptr->y == next_y))
        {
          is_dead = 1; // hit self => dead
          break;
        }
        n_ptr = n_ptr->prev;
      }

      // grow body
      n_ptr = NODE_malloc();
      n_ptr->x = next_x;
      n_ptr->y = next_y;
      n_ptr->prev = head_pos;
      head_pos->next = n_ptr;
      head_pos = n_ptr;
      // check eat
      if (!is_dead && (next_x == apple_x) && (next_y == apple_y))
      {
        score += 1;
        // re-summon
        do
        {
          // a:next apple_x
          // b:next apple_y
          c = 0;
          a = rand() % 16;
          b = rand() % 32;
          // check hit snake
          n_ptr = head_pos;
          if ((a == next_x) && (b == next_y))
            c = 1;
          while (n_ptr != NULL)
          {
            if ((n_ptr->x == a) && (n_ptr->y == b))
            {
              c = 1;
              break;
            }
            n_ptr = n_ptr->prev;
          }
        } while (c);
        apple_x = a;
        apple_y = b;
        // re-summon END#
      }
      else
      {
        // non-eaten
        n_ptr = tail_pos;
        tail_pos = tail_pos->next;
        tail_pos->prev = NULL;
        NODE_free(n_ptr);
      }

      // is dead?
      if (is_dead)
      {
        state = 90;
      }
      // continue
    }
  }

  // game over
  if (state == 90)
  {
    DrvGPIO_ClrBit(E_GPB, BUZZER);
    delay(80);
    DrvGPIO_SetBit(E_GPB, BUZZER);
    clr_all_pannal_safe();
    delay(500);
    set_all_pannal();
    delay(500);
    clr_all_pannal_safe();
    delay(500);
    set_all_pannal();
    delay(500);

    clr_all_pannal_safe();
    sprintf(str, "Score: %d", score);
    print_lcd(0, str);
    state = 91;
    // NO auto-reset #END
  }

  // render
  if (last_ticker > *t_ms)
    last_ticker = *t_ms;
  if (((*t_ms - last_ticker) >= 100) && (state < 90))
  {
    last_ticker = *t_ms;
    // render prepare
    clr_all_pannal_safe();
    // main render logic

    // render apply
    LCD_write_4x4_safe(apple_x, apple_y, ARRHEX_ICON_4x4[0]);

    n_ptr = head_pos;
    while (n_ptr != NULL)
    {
      LCD_write_4x4_safe(n_ptr->x, n_ptr->y, ARRHEX_ICON_4x4[1]);
      n_ptr = n_ptr->prev;
    }
  }
  // render SEG
  seg_show_num(score, *t_ms);
}

void claw_game_tick(int *t_ms) {
  static int x = 1, k = 1, last_x = 0, tmp;// last-x used for render LCD // 100 64+32+4
  static int data[4] = { 0x11, 0x64, 0x6C, 0x11};  // data: [ k L C x ] -> display: [x C L k]
  static int is_btn = 0;
  static int mode_timer = 0;
  static int mode_tick = 0;
  static int blink_timer = 0;
  static int BUZ = 0;
  static int BUZ_st = 0;
  static int BUZ_tick = 0;

  if ((++BUZ_tick >= 100) && (BUZ > 0)) {
    BUZ_tick = 0;
    if (BUZ_st) {               // stop buz
      DrvGPIO_SetBit(E_GPB, BUZZER);
      BUZ_st = 0;
      --BUZ;
    } else {                    // start buz
      DrvGPIO_ClrBit(E_GPB, BUZZER);
      BUZ_st = 1;
    }
  }
  // if (BUZ)

  tmp = scanKey9();
  if (tmp) {
    k = tmp;
    data[0] = SEG_num[k];
    delay(5);
    if (x == k) {
      data[3] = SEG_num[x];
    } else {
      data[3] = SEG_num[x] | 0x02;
    }
  }

  if (IS_BUTTON_PRESS != is_btn) {
    delay(10);
    is_btn = IS_BUTTON_PRESS;
    if (!IS_BUTTON_PRESS && (x != k) && (mode_timer < 2000)) {      // #TODO one-press to leave auto-mode?
      // one-pressed event
      x += ((k-x) > 0) ? 1 : -1;      // move (manual
      if (x == k) {
        // arrived
        BUZ = 3;
        data[3] = SEG_num[x];
      } else {
        // not arrived YET
        BUZ = 1;
        data[3] = SEG_num[x] | 0x02;
      }
    }
  }

  if (is_btn) {
    ++mode_timer;
  } else if (mode_timer < 2000) {
    mode_timer = 0;
  }

  if (mode_timer >= 2000) {
    if (++mode_tick >= 1000) {    // mode tick-er
      mode_tick = 0;
      x += ((k-x) > 0) ? 1 : -1;      // move (auto
      if (x == k) {         // end
        BUZ = 3;
        mode_timer = 0;   // leave the auto-mode
        data[3] = SEG_num[x];
      } else {
        data[3] = SEG_num[x] | 0x02;
      }
    }
  }


  // render

  if (mode_timer >= 2000) {
    if(blink_timer > 1000)
      blink_timer = 0;
    if (++blink_timer > 500) {
      RGB_LED(0X07);  // NONE
    } else {
      RGB_LED(0x04);  // purple
    }
  } else if (x == k) {
    RGB_LED(0x06);  // blue
  } else {
    RGB_LED(0x05);  // red
  }
  seg_show_custom(data, *t_ms);
  LED_hex(x);
  if (last_x != x) {
    last_x = x;
    print_lcd(2, "          ");
    LCD_write_8x16(2, x, ARRHEX_ICON_8x16[3]);
  }
}

int main(void)
{
  // const int RGB_LEG_cycle[] = { RED, GREEN, BLUE };
  // 24

  // char TEXT[16];

  const int id[] = {1, 3, 1, 3};
  int state = 0;
  int states = 3;
  int state_last = -1;
  int key_state = 0;
  // const int cc[] = {0x6C, 0xAD, 0x11, 0xEC};
  // const int tttt[] = {3, 2, 1, 0};

  int i = 0;       // use for cheap-timer
  int j = 0;       // use for cheap-timer
  int t = 0;       // use for cheap-timer
  int t_ms = 0;    // user for cheap-timer
  int t_clock = 0; // user for cheap-timer
  int t_s = 0;     // user for cheap-timer
  int st = 0;      // button press-time
  int r = -1;      // rotation
  int count = 0;
  ULL btick_ms = 0;
  // int L_LED = 0x07;

  int mode = 1;   // 1 => normal;; 0 => reverse num only
  int i_nseg = 3; // number of seg 0~3 >>
  int i_nseg_debug = 3;
  int i_rseg = -1; // rotation of seg +>> -<<

  // IMPORTANT
  UNLOCKREG();           // unlock register for programming
  DrvSYS_Open(48000000); // set System Clock to run at 48MHz (PLL with 12MHz crystal input)
  LOCKREG();             // lock register from programming

  srand(Get_Simple_Random_Seed());

  // interrupt
  // DrvGPIO_EnableEINT1(E_IO_RISING, E_MODE_EDGE, GPIOAB_INT_CallBack);

  // panel
  Initial_pannel();
  clr_all_pannal();

  // init all others
  Init_PINs(); // Initialize LEDs

  // debounce using
  // debounce enable (buildin)
  // DrvGPIO_SetDebounceTime(5, 1);
  // DrvGPIO_EnableDebounce(E_GPB, 15);

  // do {
  //   key_state = scanKey9();
  // } while (!key_state && !IS_BUTTON_PRESS);

  // // main <<
  // // 虎科大 012
  // for (i = 0; i < 3; ++i)
  // {
  //   LCD_write_16x16(0, i, ARRHEX_CCHAR_16x16[i]);
  // }
  // // [""]
  // LCD_write_16x16(0, 3, ARRHEX_ICON_16x16[0]);
  // // 資工系 345
  // for (i = 0; i < 3; ++i)
  // {
  //   LCD_write_16x16(0, 4 + i, ARRHEX_CCHAR_16x16[3 + i]);
  // }
  // for (i = 0; i < 3; ++i)
  // {
  //   LCD_write_16x16(1, i, ARRHEX_CCHAR_16x16[6 + i]);
  // }
  // print_lcd(2, "41343131");

  DrvGPIO_SetBit(E_GPB, BUZZER);

  // Node ini
  NODE_pool_ini();

  // init
  // booguy_game_tick(0, 0, 0);
  

  // init
  
  print_lcd(0, "CLAW 3131");
  print_lcd(3, " 123456789");
  while (1)
  {
    //
    claw_game_tick(&t_ms);

    // ticker
    if (++t_ms >= TICK_MAX)
    {
      t_ms = 0;
    }
    delay(1);
  }
  /*{

    // key pad
    key_state = scanKey9();
    if (key_state)
    {
      switch (key_state)
      {
      case 8: // up
        booguy_game_tick(t_s, -1, 0);
        break;
      case 2: // down
        booguy_game_tick(t_s, 1, 0);
        break;
      case 4: // left
        booguy_game_tick(t_s, 0, -1);
        break;
      case 6: // right
        booguy_game_tick(t_s, 0, 1);
        break;

      default:
        // booguy_game_tick(t_s, 0, 0);
        break;
      }
      delay(10);
      while (key_state == scanKey9())
      {
        delay(1);
        if (++t_ms >= 10)
          t_ms = 0;
        // booguy_game_tick(t_s, 0, 0);
      }
    }

    // ticker
  }
  */
}

//
//