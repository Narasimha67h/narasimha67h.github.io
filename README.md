# Narasimha Reddy Potireddy · Embedded Firmware Engineer

[Portfolio](https://narasimha67h.github.io/) · [Resume](assets/portfolio/Narasimha_Reddy_Resume.pdf) · [LinkedIn](https://www.linkedin.com/in/narasimha-reddy-a3136a299/)

I work with STM32 and ESP8266 in Hyderabad. My projects cover register-level C, sensor interfaces and serial debugging.

| Case study | Engineering question |
| --- | --- |
| [STM32F411RE](https://narasimha67h.github.io/#projects-3) | How do clock changes affect TIM2? |
| [Water monitor](https://narasimha67h.github.io/#projects-1) | When should a noisy reading trigger an alert? |
| [Attendance](https://narasimha67h.github.io/#projects-4) | How do I reject duplicate scans? |
| [Modbus RTU](https://narasimha67h.github.io/#projects-5) | Which registers hold voltage and frequency? |
| [IR and RF](https://narasimha67h.github.io/#projects-2) | Why did a completed transmission fail to move the fan? |
| [Cooling concept](https://narasimha67h.github.io/#projects-0) | How should a controller detect a failed handover? |

## Run the firmware logic examples

[firmware_checks.c](examples/firmware_checks.c) tests timer calculations, level filtering and per-ID cooldown on a host computer. These examples do not exercise device hardware.

```sh
cc -std=c11 -Wall -Wextra -Werror examples/firmware_checks.c -o /tmp/firmware_checks
/tmp/firmware_checks
```

## Preview the portfolio

Run `python3 -m http.server 8000` at the repository root and visit http://localhost:8000. The static page loads the existing React bundle and styles from `assets/portfolio/`. Project numbers are stable so shared links keep working.
