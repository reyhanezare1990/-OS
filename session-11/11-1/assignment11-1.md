
# چالش اول - مدیریت آرگومان‌های پیچیده در حافظه

## صورت مسئله

برنامه‌ای به زبان C بنویسید که با استفاده از struct و اشاره‌گر void دو عدد را به یک نخ ارسال کند. نخ باید اعداد را استخراج کرده، با یکدیگر جمع کند و نتیجه را نمایش دهد.

## کد برنامه

```c
#include <stdio.h>
#include <pthread.h>

struct Data
{
    int a;
    int b;
};

void *calculate_sum(void *arg)
{
    struct Data *data = (struct Data *)arg;

    int sum = data->a + data->b;

    printf("First number: %d\n", data->a);
    printf("Second number: %d\n", data->b);
    printf("Sum: %d\n", sum);

    return NULL;
}

int main()
{
    pthread_t thread;

    struct Data numbers = {10, 20};

    if (pthread_create(&thread, NULL, calculate_sum, &numbers) != 0)
    {
        printf("Thread creation failed.\n");
        return 1;
    }

    pthread_join(thread, NULL);

    return 0;
}
```

## توضیح برنامه

ابتدا با استفاده از struct یک ساختار شامل دو متغیر عددی تعریف کردم.

سپس در تابع main دو عدد 10 و 20 را داخل ساختار قرار دادم و با استفاده از تابع pthread_create آدرس ساختار را به نخ جدید ارسال کردم.

تابع calculate_sum آرگومان را به صورت اشاره‌گر void دریافت می‌کند. با استفاده از Cast، نوع اشاره‌گر به struct Data تبدیل می‌شود.

سپس دو عدد از ساختار استخراج شده و حاصل جمع آن‌ها نمایش داده می‌شود.

در پایان از تابع pthread_join استفاده کردم تا برنامه اصلی تا پایان اجرای نخ منتظر بماند.

## کامپایل برنامه

```bash
gcc -Wall -pthread thread_struct.c -o thread_struct
```

## اجرای برنامه

```bash
./thread_struct
```

## خروجی مورد انتظار

```text
First number: 10
Second number: 20
Sum: 30
```

## نتیجه گیری

در این تمرین با نحوه ایجاد نخ و ارسال چند آرگومان به آن با استفاده از struct و اشاره‌گر void آشنا شدم. همچنین نحوه تبدیل نوع اشاره‌گر و دسترسی به اطلاعات ساختار را یاد گرفتم.

## تصویر خروجی

![خروجی تمرین](images/challenge1.png)
