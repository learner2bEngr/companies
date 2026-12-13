
#include "ocv.h"


/**
* calculating the voltage by using the polynomial coefficients 
* here it is ocv_derv that is like h jacobian defining
* @param soc
* @returns ocv voltage
*/
float ocv_deriv(float soc)
{

//from the limberg poly equation derived ocv and then using that derived this poly by modifying the max and min voltages
    float voltage =
      4564.192132464751 * pow(soc, 8) - 19042.295634554375 * pow(soc, 7)
      + 33193.19300226469 * pow(soc, 6) - 31298.80393450798 * pow(soc, 5)
      + 17298.038867301486 * pow(soc, 4) - 5696.800958514658 * pow(soc, 3)
      + 1091.7906442057224 * pow(soc, 2) - 111.80567076878404 * pow(soc, 1)
      + 5.297967698706491;

  return voltage;
}


/**
* calculating the voltage by using the polynomial coefficients 
*
* @param soc
* @returns ocv voltage
*/
float o_c_v(float soc)
{

//from the limberg poly equation derived ocv and then using that derived this poly by modifying the max and min voltages
      float voltage = 507.132459162750081 * pow(soc, 9)  -2380.286954319296910 * pow(soc, 8)
      + 4741.884714609242110 * pow(soc, 7) - 5216.467322417996911 * pow(soc, 6)
      + 3459.607773460297267 * pow(soc, 5) - 1424.200239628664576 * pow(soc, 4)
      + 363.930214735240781 * pow(soc, 3) - 55.902835384392020 * pow(soc, 2)
      + 5.297967698706491 * soc +3.204805873130849;

      
      //printf("\n OCV:****************************************** voltage for given soc[%.3f] is ,%.3f  ***************************************\n",soc, voltage);

  return voltage;
}

/**
* calculating the soc by using the polynomial coefficients 
* the below functon derives soc from the given measured voltage
* @param voltage
* @returns soc 
*/

float ocv_get_soc_by_voltage(int16_t voltage_ocv)
{
  float voltage=0 ;
  voltage = ((float)voltage_ocv)/1000.0f;

//from the limberg poly equation derived ocv and then using that derived this poly by modifying the max and min voltages
float soc =
      -334.250989501960589 * pow(voltage, 9) + 11037.789505689845100 * pow(voltage, 8)
      -161733.771590641699731 * pow(voltage, 7) + 1380096.342790621332824 * pow(voltage, 6)
      -7557661.298977221362293 * pow(voltage, 5) + 27542963.605884905904531 * pow(voltage, 4)
      -66797605.661967419087887 * pow(voltage, 3) + 103950314.270092546939850 * pow(voltage, 2)
      -94186783.084596335887909 * voltage + 37856166.261271148920059;

  return soc;
}