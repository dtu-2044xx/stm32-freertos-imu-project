#include "io.h"
#include <stdio.h>
#include "ansi.h"

#define GYRO_SENSITIVITY_FIXED  573
#define ACCEL_SENSITIVITY_FIXED  4
#define MAG_SENSITIVITY_FIXED   9

volatile uint8_t gSensorReady = 0;
volatile int32_t offsetx = 0, offsety = 0, offsetz = 0;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == GPIO_PIN_10) {
		gSensorReady = 1;
	}
}

void printFix(int32_t i) {
	// Prints a signed 16.16 fixed point number
	if ((i & 0x80000000) != 0) { // Handle negative numbers
		printf("-");
		i = ~i + 1;
	}
	printf("%ld.%04ld", i >> 16, 10000 * (uint32_t)(i & 0xFFFF) >> 16);
	// Print a maximum of 4 decimal digits to avoid overflow
}



int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart2, (uint8_t*) ptr, len, HAL_MAX_DELAY);
    return len;
}

void AGWhoAmITest() {
	uint8_t agDeviceId = 0;
	HAL_StatusTypeDef status;

	status = HAL_I2C_IsDeviceReady(&hi2c1, (AG_I2C_ADDR << 1), 2, 100);
	if (status == HAL_OK) {
		printf("AG found at 0x%X\r\n", AG_I2C_ADDR);

		status = HAL_I2C_Mem_Read(&hi2c1, (AG_I2C_ADDR << 1), WHO_AM_I_REG, 1, &agDeviceId, 1, HAL_MAX_DELAY);

		if (status == HAL_OK) {
			printf("Received WHO-AM-I value: 0x%X\r\n", agDeviceId);
			printf("Expected WHO-AM-I value: 0x%X\r\n", WHO_AM_I_AG_VAL);
			if (agDeviceId == WHO_AM_I_AG_VAL) {
				printf("The values match\r\n");
			} else {
				printf("The values DO NOT match\r\n");
			}
		} else {
			printf("Could not read from the WHO_AM_I register\r\n");
		}
	} else {
		printf("AG not found, likely a wiring issue\r\n");
	}
}

void MWhoAmITest() {
	uint8_t agDeviceId = 0;
	HAL_StatusTypeDef status;

	status = HAL_I2C_IsDeviceReady(&hi2c1, (M_I2C_ADDR << 1), 2, 100);
	if (status == HAL_OK) {
		printf("M found at 0x%X\r\n", M_I2C_ADDR);

		status = HAL_I2C_Mem_Read(&hi2c1, (M_I2C_ADDR << 1), WHO_AM_I_REG, 1, &agDeviceId, 1, HAL_MAX_DELAY);

		if (status == HAL_OK) {
			printf("Received WHO-AM-I value: 0x%X\r\n", agDeviceId);
			printf("Expected WHO-AM-I value: 0x%X\r\n", WHO_AM_I_M_VAL);
			if (agDeviceId == WHO_AM_I_M_VAL) {
				printf("The values match\r\n");
			} else {
				printf("The values DO NOT match\r\n");
			}
		} else {
			printf("Could not read from the WHO_AM_I register\r\n");
		}
	} else {
		printf("M not found, likely a wiring issue\r\n");
	}
}



void LSM9DS1Init() {
	HAL_StatusTypeDef status;
	uint8_t regVal;

	// Configure Gyro with ODR = 119Hz and FS = +/- 245 dps
	regVal = 0x40;
	status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG1_G, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status == HAL_OK) {
		// Configure Accel with ODR = 119Hz and FS = +/- 2g
		status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG6_XL, 1, &regVal, 1, HAL_MAX_DELAY);
		if (status == HAL_OK) {
			// Configure interrupt signal
			regVal = 0x04;
			status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG8, 1, &regVal, 1, HAL_MAX_DELAY);
			if (status == HAL_OK) {
				// Enable Gyro Data-Ready interrupt on pin INT1
				regVal = 0x02;
				status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), INT1_CTRL, 1, &regVal, 1, HAL_MAX_DELAY);
				if (status == HAL_OK) {
					// FIFO config
					regVal = 0x00;
					status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG9, 1, &regVal, 1, HAL_MAX_DELAY);
					if (status == HAL_OK) {
						regVal = 0x7C;
    					status = HAL_I2C_Mem_Write(&hi2c1, (M_I2C_ADDR << 1), CTRL_REG6_XL, 1, &regVal, 1, HAL_MAX_DELAY);
						if(status == HAL_OK){
							regVal = 0x08;
    						status = HAL_I2C_Mem_Write(&hi2c1, (M_I2C_ADDR << 1), CTRL_REG9, 1, &regVal, 1, HAL_MAX_DELAY);
							if(status == HAL_OK){
								regVal = 0x00;
    							status = HAL_I2C_Mem_Write(&hi2c1, (M_I2C_ADDR << 1), CTRL_REG8, 1, &regVal, 1, HAL_MAX_DELAY);
							}
						}
						printf("LSM9DS1 successfully configured\r\n");
					} else {
						printf("Could not enable FIFO\r\n");
					}
				} else {
					printf("Could not configure gyro interrupt\r\n");
				}
			} else {
				printf("Could not configure interrupt signal\r\n");
			}
		} else {
			printf("Could not configure Accel\r\n");
		}
	} else {
		printf("Could not configure Gyro\r\n");
	}
}


void printReadings(sensorReading_t sr){
	gotoxy(5,2);
	clreol();
	printFix(sr.gx);

	gotoxy(5,3);
	clreol();
	printFix(sr.gy);

	gotoxy(5,4);
	clreol();
	printFix(sr.gz);

	gotoxy(5,5);
	clreol();
	printFix(sr.ax);

	gotoxy(5,6);
	clreol();
	printFix(sr.ay);

	gotoxy(5,7);
	clreol();
	printFix(sr.az);

	gotoxy(5,8);
	clreol();
	printFix(sr.gx);

	gotoxy(5,9);
	clreol();
	printFix(sr.gy);

	gotoxy(5,10);
	clreol();
	printFix(sr.gz);
}




HAL_StatusTypeDef readSensor(uint8_t addr, uint8_t r, int16_t *x, int16_t *y, int16_t *z) {
	HAL_StatusTypeDef status;
	uint8_t buf[6];

	status = HAL_I2C_Mem_Read(&hi2c1, (AG_I2C_ADDR << 1), r, 1, buf, 6, HAL_MAX_DELAY);
	if (status == HAL_OK) {
		*x = (int16_t)((buf[1] << 8) | buf[0]);
		*y = (int16_t)((buf[3] << 8) | buf[2]);
		*z = (int16_t)((buf[5] << 8) | buf[4]);
	}
	return status;
}

HAL_StatusTypeDef readGyro(sensorReading_t *sr,sensorCalibration_t sc) {
	int16_t x,y,z;
	readSensor(AG_I2C_ADDR,OUT_X_L_G, &x,&y,&z);
	sr->gx = ((int32_t)x)*GYRO_SENSITIVITY_FIXED-sc.x;
	sr->gy = ((int32_t)y)*GYRO_SENSITIVITY_FIXED-sc.y;
	sr->gz = ((int32_t)z)*GYRO_SENSITIVITY_FIXED-sc.z;
}

HAL_StatusTypeDef readAccel(sensorReading_t *sr) {
	int16_t x,y,z;
	readSensor(AG_I2C_ADDR, OUT_X_L_A, &x,&y,&z);
	sr->ax = ((int32_t)x)*ACCEL_SENSITIVITY_FIXED;
	sr->ay = ((int32_t)y)*ACCEL_SENSITIVITY_FIXED;
	sr->az = ((int32_t)z)*ACCEL_SENSITIVITY_FIXED;
}

HAL_StatusTypeDef readMag(sensorReading_t *sr){
	int16_t x,y,z;
	readSensor(M_I2C_ADDR, OUT_X_L_M, &x,&y,&z);
	sr->mx = ((int32_t)x)*MAG_SENSITIVITY_FIXED;
	sr->my = ((int32_t)y)*MAG_SENSITIVITY_FIXED;
	sr->mz = ((int32_t)z)*MAG_SENSITIVITY_FIXED;
}
void printReadingOverhead(){
  printf("Sensor Readins:");
  gotoxy(0,2);
  printf("GX:");
  gotoxy(0,3);
  printf("GY:");
  gotoxy(0,4);
  printf("GZ:");
  gotoxy(0,5);
  printf("AX:");
  gotoxy(0,6);
  printf("AY:");
  gotoxy(0,7);
  printf("AZ:");
  gotoxy(0,8);
  printf("GX:");
  gotoxy(0,9);
  printf("GY:");
  gotoxy(0,10);
  printf("GZ:");
}

void calibrate(sensorCalibration_t *sc){
	sensorReading_t reading;
	uint8_t i, samplesize, q;
	int32_t x=0,y=0,z=0;
	q = 6;
	samplesize = 1<<q;
	while(i<samplesize){
		do{
			gSensorReady = 0;
			i++;
			readGyro(&reading,*sc);
			x+= reading.gx>>6;
			y+= reading.gy>>6;
			z+= reading.gz>>6;
		}while(gSensorReady);
	}
	sc->x+= x;
	sc->y+= y;
	sc->z+= z;
}

void initCalibration(sensorCalibration_t *sc){
	sc->x = 0;
	sc->y = 0;
	sc->z = 0;
}

void setUpSensor(){
	clrscr();
    AGWhoAmITest();
	MWhoAmITest();
    LSM9DS1Init();
	//HAL_Delay(5000);
    clrscr();
	printReadingOverhead();
}



void readAndPrintSensor(){
	sensorCalibration_t calibration;
	initCalibration(&calibration);
	calibrate(&calibration);

	while(1){
		sensorReading_t reading;
		do{
			gSensorReady = 0;
			readGyro(&reading, calibration);
    		readAccel(&reading);
			readMag(&reading);
			printReadings(reading);
		}while(gSensorReady);
	}
}
