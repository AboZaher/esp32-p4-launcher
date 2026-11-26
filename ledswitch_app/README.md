# LED Switch – אפליקציה ללאנצ'ר ESP32-P4

מתג ON / OFF ונורת LED על המסך שנדלקת כשהמתג ON.
נוגעים במתג או בנורה כדי להדליק ולכבות. בבקר: **A** מחליף מצב, **X** יוצא.

![LED Switch](screenshot.png)

| | |
|---|---|
| id | `zaher.led` |
| גרסה | 1.0.0 (`version.txt`) |
| רישיון | MIT |
| נבדק על | Guition 4.3" עם שבב v3.2, לאנצ'ר 0.36.1 |

## קבצים
- `main.c`: קוד האפליקציה (מצייר את הנורה והמתג, מטפל במגע ובבקר)
- `build.py`: סקריפט הבנייה
- `icon.png`: אייקון 88x88 למסך הבית
- `version.txt`: מספר הגרסה

## בנייה
האפליקציה משתמשת ב-SDK וב-`edu_ui` (ממשק המגע) מהפרויקט של המורה, לכן בונים אותה מתוך תיקיית המקור שלו:

1. `git clone https://github.com/giltal/ESP32_P4_Launcher`
2. מעתיקים את התיקייה הזאת אל `ESP32_P4_Launcher/apps/zaher_led/`
3. ב-PowerShell עם ESP-IDF 5.5.6 (`. C:\esp\esp-idf\export.ps1`):
   `python apps\zaher_led\build.py`

התוצאה: `build/zaher_led/ledswitch.papp`, ועותק מוכן ל-Store ב-`community/ledswitch/`.

## התקנה על הכרטיס
- **בלי כבל:** מעתיקים את `SDcard/apps/ledswitch` (בריפו הזה) אל `apps` בכרטיס.
- **דרך USB:** `python tools\papp_dev.py --port COM4 deploy build\zaher_led\ledswitch.papp`

## Store
נשלחה ל-Store של הלאנצ'ר (תיקיית Community):
https://github.com/giltal/ESP32_P4_Launcher/pull/74
