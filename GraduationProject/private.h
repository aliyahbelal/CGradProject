#pragma once
#ifndef PRIVATE_H
#define PRIVATE_H

/* بيانات دخول الأدمن الداخلية */
#define ADMIN_USERNAME       "admin"
#define ADMIN_PASSWORD       "admin123"

/* ثوابت توليد الباسورد العشوائي */
#define PASS_CHARSET         "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
#define PASS_CHARSET_LEN     62

/* معاملات التحقق من الاسم الثلاثي والسن */
#define MIN_NAME_WORDS       3
#define MIN_CLIENT_AGE       18
#define MAX_CLIENT_AGE       120

#endif /* PRIVATE_H */
