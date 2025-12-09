/*
 * main.c
 *
 *  Created on: Mar 12, 2022
 *      Author: hp
 */

#include <avr/io.h>
#include <util/delay.h>
#include <string.h>
#include <avr/eeprom.h>
#include "types_macros.h"
#include "KEYPAD.H"
#include "LCD.h"
#include "SERVO.h"
#include "lm35_sensor.h"




uint8 rooms(uint8 use)

{
	switch(use)
	{// this function simply is a switch case
	case 1:// case one if the user choose room one
		if(BIT_IS_CLEAR(PORTC,0))
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R1 State: OFF");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("ON:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(opr==9)
				{
					SET_BIT(PORTC,0);
					break;
				}
			}
		}
		else
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R1 State: ON");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("OFF:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(get_Value()==9)
				{
					CLEAR_BIT(PORTC,0);
					break;
				}
			}
		}
		break;

	case 2:
	{
		if(BIT_IS_CLEAR(PORTC,1))
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R2 State: OFF");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("ON:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(opr==9)
				{
					SET_BIT(PORTC,1);
					break;
				}
			}
		}
		else
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R2 State: ON");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("OFF:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(opr==9)
				{
					CLEAR_BIT(PORTC,1);
					break;
				}
			}
		}

	}break;

	case 3:
	{
		if(BIT_IS_CLEAR(PORTC,6))
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R3 State: OFF");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("ON:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(opr==9)
				{
					SET_BIT(PORTC,6);
					break;
				}
			}
		}
		else
		{
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("R3 State: ON");
			_delay_ms(20);
			LCD_SendCommand(NEXT_LINE);
			_delay_ms(20);
			LCD_PrintString("OFF:9 ");
			_delay_ms(20);
			while(1)
			{
				uint8 opr=0;
				opr= get_Value();
				if(opr==9)
				{
					CLEAR_BIT(PORTC,6);
					break;
				}
			}
		}
	}break;
	}
	return 1;
}

int main()
{

/*************************************************************************************   THE EEPROM AT THE BEGAINNING OF THE PROGRAM  *****************************************************************************************/

	if(eeprom_read_byte((uint8*)0)==255 && eeprom_read_byte((uint8*)1)==255 && eeprom_read_byte((uint8*)2)==255 && eeprom_read_byte((uint8*)3)==255 && eeprom_read_byte((uint8*)4)==255)
	{// all tha spaces of the eeprom at first time is set to be 255 , so that's the to know that the first time of using the program.
		eeprom_write_byte((uint8*)0,0);//set the needed places of the eeprom to be zero
		eeprom_write_byte((uint8*)1,0);//set the needed places of the eeprom to be zero
		eeprom_write_byte((uint8*)2,0);//set the needed places of the eeprom to be zero
		eeprom_write_byte((uint8*)3,0);//set the needed places of the eeprom to be zero
		eeprom_write_byte((uint8*)4,0);//set the needed places of the eeprom to be zero
		eeprom_write_byte((uint8*)5,0);//set the needed places of the eeprom to be zero , I use this one as flag to make the password at the first time only
	}


/************************************************************************************ BEFORE WHILE(1) *******************************************************************************************************************/
	SET_BIT(SREG,7);// set the global interrupt flag because of the timers

	CLEAR_BIT(DDRA,2);// make the pin of the sensor as input
	DDRB = 0xff;//activate the lcd data port
	PORTB = 0;

	DDRD = 0x0E;// activate control port lcd
	PORTD = 0;

	SET_BIT(DDRD,0);// active the led pin of the AIRCOND to be output
	CLEAR_BIT(PORTD,0);
	SET_BIT(DDRD,4);// active the led pin of the HEATER to be input
	CLEAR_BIT(PORTD,4);

	Configuration lcd = {1 ,2 ,3 , PortD , PortB , _8bits ,_2Line,_5_10};// state the lcd structure
	LCD_Init(&lcd);

	DDRC = 0xf0;// active the port of the keypad

	servo_init();// activate the motor pin
	servo_rotate(0);

	ADC_init();// activate the ADC



	// num1 array to get the password into it
	uint8 num1[6] ;
	// num2 array to compare it with num1 to confirm the password
	uint8 num2[6] ;
	// the array of the selected temprature to adjust the WEATHER system
	uint8 deg[3] ;

	Timer_ConfigType timer2 = {TIMER2 , NORMAL , F_CPU_1024_timer2 , 0 , 0 };// timer2 to open the door when the password is correct
	Timer_ConfigType timer0 = {TIMER0 , NORMAL , F_CPU_256 , 0 , 0 };// timer1 to set the alarms for the thieves

	SET_BIT(DDRC,7);// set the buzzer pin to be output
	SET_BIT(DDRD,6);// set the alarm led pin to be output

	uint8 i = 0;
	uint8 flag1 = 0;
	uint8 flag2 = 0;
	uint8 trick = 0;
	uint8 temp = 0;
	uint8 r = 0;
	uint8 use = 0;
	uint8 flag9=0;

	SET_BIT(DDRC,0);//ROOM1
	SET_BIT(DDRC,1);//ROOM2
	SET_BIT(DDRC,6);//ROOM3

	Timer_init(&timer2);// init the timer to open the door

/********************************************************************************************************************************************************************************************************************/

	while(1)
	{


/********************************************************************************************* SELECT THE NEEDED PASSWORD *********************************************************************************************************/
		if(eeprom_read_byte((uint8*)5)==0)// check the flag of the eeprom
		{
			while(1)// while loop till the user enter the new password and confirm it.
			{

				LCD_SendCommand(DISPLAY_CLEAR);// first clear the lcd
				_delay_ms(20);
				LCD_PrintString("ENTER NEW "); // display string enter new.
				_delay_ms(20);
				LCD_SendCommand(NEXT_LINE); // new function i made it to go to the next line of the lcd.
				_delay_ms(20);
				LCD_PrintString("PASSWORD."); // print the string password
				_delay_ms(20);
				for(i=0 ; i<5 ; i++) // for loop of five to insert five digits.
				{
					num1[i] = get_Value();// get value from the keypad
					eeprom_write_byte((uint8*)i,num1[i]);// save the selected value to the eeprom
					if(i==0)
						LCD_SendCommand(DISPLAY_CLEAR);// first clear the lcd.
					else
						LCD_SendCommand(CURSOR_SHIFT_RIGHT);// after that every time after inserting a new digit shift right.
					_delay_ms(20);
					LCD_PrintCharacter(num1[i] + 48);// display the number.
					_delay_ms(20);
				}
				// after that show the next string
				LCD_SendCommand(DISPLAY_CLEAR);
				_delay_ms(20);
				LCD_PrintString("PLEASE CONFIRM");
				_delay_ms(20);
				LCD_SendCommand(NEXT_LINE);
				_delay_ms(20);
				LCD_PrintString("IT.");
				_delay_ms(20);

				for(i=0 ; i<5 ; i++)// in this for loop we repeat the previous loop but for num2 to confirm
				{
					num2[i] = get_Value();// get the value of the keypad
					if(i==0)
						LCD_SendCommand(DISPLAY_CLEAR);// clear the lcd at first
					else
						LCD_SendCommand(CURSOR_SHIFT_RIGHT);// shift after each insertion
					_delay_ms(20);
					LCD_PrintCharacter(num2[i] + 48);// display the number on the lcd
					_delay_ms(20);
				}

				for(i=0 ; i<5 ; i++)// here we compare num1 and num2
				{
					if(num1[i] != num2[i])
					{
						LCD_SendCommand(DISPLAY_CLEAR);
						_delay_ms(20);
						LCD_PrintString("UNMATCHED");// the string unmatched.
						_delay_ms(1000);
						flag1 = 0;
						break;
					}
					else
						flag1 = 1;
				}

				if(flag1 == 1)// if num1 == num2 break from while
					break;
			}
			eeprom_write_byte((uint8*)5,1);//set the flag of the eeprom
/***************************************************************************************************************************************************************************************************************************/






			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("CONFIRMED");// string confirmed
			_delay_ms(2000);






/******************************************************************************   AFTER THE CONFIRMATION OF THE PW NOW WE ASK FOR THE RIGHT PW    ***************************************************************************/
		}// the curley bracket of the if statement of the eeprom.
		while(1)
		{ // the next stage is to ask for the right password
			LCD_SendCommand(DISPLAY_CLEAR);
			_delay_ms(20);
			LCD_PrintString("ENTER PASSWORD");// the string enter password
			_delay_ms(20);
			// the r for loop to dedicate the wrong pw times
			for(r=0 ; r<3 ;r++)
			{
				//the i for loop to receive the input password from the user
				for(i=0 ; i<5 ; i++)
				{
					num2[i] = get_Value();
					if(i==0)
						LCD_SendCommand(DISPLAY_CLEAR);
					else
						LCD_SendCommand(CURSOR_SHIFT_RIGHT);
					_delay_ms(20);
					LCD_PrintCharacter(num2[i] + 48);
					_delay_ms(20);
				}
				//the next for loop to compare the input with the right password
				for(i=0 ; i<5 ; i++)
				{
					if(eeprom_read_byte((uint8*)i) != num2[i])
					{
						LCD_SendCommand(DISPLAY_CLEAR);
						_delay_ms(20);
						LCD_PrintString("WRONG");
						_delay_ms(1000);
						LCD_SendCommand(DISPLAY_CLEAR);
						_delay_ms(20);
						LCD_PrintCharacter((2-r) + 48 );
						LCD_SendCommand(CURSOR_SHIFT_RIGHT);
						LCD_PrintString("ATTEMPTS LEFT.");
						flag2 = 0;// if there is any miss match clear the flag and break the loop
						break;
					}
					else if(i==4)
					{
						flag2 = 1; // if the counter reach 4 set the flag and break the loop.
						break;
					}
				}
				/***************************************************************************************************************************/
				if(flag2 == 1)// as soon as the flag is one break the bigger loop
				{break;}
				else if(flag2==0 && r==2)// if the flag is clear and the counter of the bigger loop is 2 break the loop
				{break;}
			}
			if(flag2 == 0)// if wrong password
			{
				if(check())// check high temperature
					goto hash3;
				hash3:
				Timer_init(&timer0);
				LCD_SendCommand(DISPLAY_CLEAR);
				_delay_ms(20);
				LCD_PrintString("THEFT ATTEMPTED.");// the string theft attempted
				while(trick<23)//hang the system for 30 seconds , 23 is an approximate number to reach 30 seconds in real time.
				{// this delay is used to keep the string "theft attempted" displayed on the lcd
					_delay_ms(1000);
					trick++;
				}
				trick = 0;
			}

			/***********************************************************************************  WHEN THE INPUT PASSWORD IS TRUE  ********************************************************************************************/

			else if(flag2 == 1)// if true password
			{
				temp = LM35_readtemp();// read the temperature
				uint8 tvc = 0;//this variable is used when the user need to close the home and ask anyone the right password

				while(1)
				{
					LCD_SendCommand(DISPLAY_CLEAR);
					_delay_ms(20);
					LCD_PrintString("Room1:1  Room2:2 ");
					_delay_ms(20);
					LCD_SendCommand(NEXT_LINE);
					_delay_ms(20);
					LCD_PrintString("Room3:3   Temp:4 ");
					_delay_ms(20);
					LCD_GoTo(2, 0);
					_delay_ms(20);
					LCD_PrintString("Weather:5  Lock:6");
					_delay_ms(20);
					LCD_GoTo(3, 0);
					_delay_ms(20);
					LCD_PrintString("DOOR:7  CLOSE:8");
					_delay_ms(20);

					uint8 opr=0;
					opr=get_Value();// when the user choose a specific choice , i put it in a variable
					_delay_ms(20);

					if(opr==1 || opr==2 || opr==3)
					{
						while(1)
						{
							rooms(opr);// call the function of the rooms

								break;// after that back to the main menu
						}
					}

					/***********************  TO SHOW THE TEMPRATURE  **********************************/
					else if(opr==4)
					{
						while(1)
						{
							temp = LM35_readtemp();// read the temperature
							LCD_SendCommand(DISPLAY_CLEAR);
							_delay_ms(20);
							LCD_PrintString("The Temprature is ");
							_delay_ms(20);
							LCD_intgerToString(temp);// display the temperature
							_delay_ms(20);
							LCD_SendCommand(NEXT_LINE);
							_delay_ms(20);
							LCD_PrintString("Back:3");
							_delay_ms(20);
							uint8 opr2=0;
							opr2=get_Value();// put the selected value in a variable
							if(opr2==3)
								break; // back to the main menu

						}
					}

					/*********************** THE Weather mode  ***************************************/
					else if(opr==5)
					{
						uint8 flag1=0;// the flag is to display if the weather
						while(1)
						{
							SET_BIT(DDRD,0);// make AIR pin output
							SET_BIT(DDRD,4);// make HEAT pin output
							LCD_SendCommand(DISPLAY_CLEAR);
							_delay_ms(20);
							LCD_PrintString("THE STATE IS : ");
							_delay_ms(20);
							if(!flag1)// at first the flag is zero
							{
								LCD_PrintString("OFF.");// display of
								_delay_ms(20);
							}
							else
							{
								LCD_PrintString("ON.");//display on
								_delay_ms(20);
							}
							LCD_SendCommand(NEXT_LINE);
							_delay_ms(20);
							LCD_PrintString("ON:9  OFF:3  Back:4");
							_delay_ms(20);
							uint8 opr1 =0;
							opr1=get_Value();
							if(opr1==9)
							{
								flag1=1;//when the user click 9 , set the flag to display on
								temp = LM35_readtemp();// read the temperature
								LCD_GoTo(2, 0);// go to the second line
								_delay_ms(20);
								LCD_PrintString("SELECT A DEGREE:");
								_delay_ms(20);
								// select the wanted degree
								deg[0] = get_Value();
								LCD_intgerToString(deg[0]);
								_delay_ms(20);
								deg[1] = get_Value();
								LCD_intgerToString(deg[1]);
								_delay_ms(20);

								if((temp%10)>deg[0] || (temp/10)>deg[1])// if the input degree is lower than the temp
								{
									SET_BIT(PORTD,0);//active the AIRCOND
								}
								else if((temp%10)<deg[0] || (temp/10)<deg[1])// if the input degree is bigger than the temp
								{
									SET_BIT(PORTD,4);// active the HEATER
								}
							}
							else if(opr1 == 3)// if the user choose to turn it of
							{
								flag1=0;// display off
							}
							else if(opr1==4)
							{
								break;//back to the main menu
							}

						}
					}
					/********************************  WHEN THE USER LEAVE THE HOME  **********************************/
					else if(opr==6)
					{
						break;// break this while loop &%&
					}
					/********************************  TO CONTROL THE DOOR  *******************************************/
					else if(opr==7)
					{
						while(1)
						{

							LCD_SendCommand(DISPLAY_CLEAR);
							_delay_ms(20);
							LCD_PrintString("The Door is ");
							_delay_ms(20);
							if(!flag9)
							{
								LCD_PrintString("CLOSED.");
								_delay_ms(20);
							}
							else
							{
								LCD_PrintString("OPEN.");
								_delay_ms(20);
							}
							LCD_SendCommand(NEXT_LINE);
							_delay_ms(20);
							LCD_PrintString("OPEN:9 CLOSE:6 Back:3");
							_delay_ms(20);
							uint8 opr8=0;
							opr8=get_Value();
							if(opr8==9)
							{
								servo_rotate(90);
								flag9=1;
							}
							else if(opr8==6)
							{
								servo_rotate(0);
								flag9=0;
							}
							else if(opr8==3)
							{
								break;
							}
						}
					}
				}//
				LCD_SendCommand(DISPLAY_CLEAR);// get here &%&
				_delay_ms(20);
				LCD_PrintString("PLEASE PRESS 2.");
				_delay_ms(20);
				tvc = get_Value();
				if(tvc==2)
				{
					break;// to break  the second loop click 2 &%&
				}

			}



		}
	}
}
