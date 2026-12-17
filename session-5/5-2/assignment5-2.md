
# چالش دوم - تحلیل ساختار دستور

## صورت مسئله

ساختار دستور زیر را تحلیل کنید:

```bash
dmesg | grep -i error > kernel_errors.log
```

## توضیح بخش‌های دستور

- dmesg : نمایش پیام‌های هسته سیستم‌عامل.
- | : انتقال خروجی یک دستور به ورودی دستور بعدی.
- grep : جست‌وجو و فیلتر کردن متن.
- -i : نادیده گرفتن تفاوت حروف بزرگ و کوچک.
- error : عبارت مورد جست‌وجو.
- > : هدایت خروجی به فایل و جایگزینی محتوای قبلی آن.
- kernel_errors.log : فایل ذخیره نتایج.

## بررسی عملی

به دلیل محدودیت دسترسی به پیام‌های هسته در سیستم‌عامل macOS، از داده‌های آزمایشی استفاده شد.

### ایجاد فایل نمونه

```bash
printf 'System started\nERROR: Disk failure\nNetwork connected\nError: Driver failed\n' > sample_kernel.log
```

### فیلتر کردن پیام‌های خطا

```bash
cat sample_kernel.log | grep -i error > kernel_errors.log
```

### نمایش محتوای فایل

```bash
cat kernel_errors.log
```

## خروجی

```text
ERROR: Disk failure
Error: Driver failed
```

این پیام‌ها آزمایشی هستند و خطاهای واقعی سیستم نیستند.

## نتیجه‌گیری

دستور اصلی، پیام‌های هسته سیستم‌عامل را دریافت کرده و خطوط حاوی عبارت error را بدون توجه به بزرگی و کوچکی حروف، در فایل kernel_errors.log ذخیره می‌کند.

## تصویر خروجی

![خروجی تمرین](images/challenge2.png)
