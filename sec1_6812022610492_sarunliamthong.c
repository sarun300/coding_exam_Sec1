#include <stdio.h>

// ประกาศฟังก์ชัน
float getHourlyRate(char level);
float calculateTotalOT(float ot_hours[], int days);
float calculateGross(float rate, float total_ot);
float calculateDeductionRate(char level);
float calculateNetIncome(float gross, float deductionRate);

int main() {
    int days;
    float ot_hours[10];
    char incomeLevel;
    float total_ot, hourly_rate, gross_income, deductionRate, net_income;

    printf("*** OT and Tax Calculator ***\n");

    // รับจำนวนวันโอที
    printf("Enter number of OT Days (1-10): ");
    scanf("%d", &days);

    // รับชั่วโมงโอทีแต่ละวัน
    for (int i = 0; i < days; i++) {
        printf("Enter OT hours for Day %d: ", i + 1);
        scanf("%f", &ot_hours[i]);
        if (i < days - 1) printf("... (Input Continue) ...\n");
    }

    // ระดับรายได้
    printf("Enter Income Level (L, M, H): ");
    scanf(" %c", &incomeLevel);

    // คำนวณส่วนต่าง ๆ
    hourly_rate = getHourlyRate(incomeLevel);
    total_ot = calculateTotalOT(ot_hours, days);
    gross_income = calculateGross(hourly_rate, total_ot);
    deductionRate = calculateDeductionRate(incomeLevel);
    net_income = calculateNetIncome(gross_income, deductionRate);

    // แสดงผลลัพธ์
    printf("\n--- Income Summary ---\n");
    switch (incomeLevel) {
        case 'L': case 'l':
            printf("Income Level: Low (75 THB/hr)\n"); break;
        case 'M': case 'm':
            printf("Income Level: Medium (120 THB/hr)\n"); break;
        case 'H': case 'h':
            printf("Income Level: High (180 THB/hr)\n"); break;
        default:
            printf("Income Level: Unknown\n"); break;
    }

    printf("OT Hours Recorded (%d): ", days);
    for (int i = 0; i < days; i++) {
        printf("%.2f", ot_hours[i]);
        if (i < days - 1) printf(", ");
    }
    printf("\n");

    printf("Total OT Hours: %.2f hrs\n", total_ot);
    printf("Total Gross Income: %.2f THB\n", gross_income);
    printf("Total Deduction Rate: %.2f%%\n", deductionRate * 100);
    printf("Net Income: %.2f THB\n", net_income);

    return 0;
}

// คืนค่าอัตรารายได้ต่อชั่วโมงตามระดับรายได้
float getHourlyRate(char level) {
    switch (level) {
        case 'L': case 'l': return 75.0;
        case 'M': case 'm': return 120.0;
        case 'H': case 'h': return 180.0;
        default: return 75.0;
    }
}

// รวมจำนวนชั่วโมง OT ทั้งหมด
float calculateTotalOT(float ot_hours[], int days) {
    float total = 0;
    for (int i = 0; i < days; i++)
        total += ot_hours[i];
    return total;
}

// คำนวณรายได้รวมก่อนหัก
float calculateGross(float rate, float total_ot) {
    return rate * total_ot;
}

// อัตราหักรวม (ภาษี+กองทุน)
float calculateDeductionRate(char level) {
    switch (level) {
        case 'L': case 'l': return 0.10; // 10%
        case 'M': case 'm': return 0.15; // 15%
        case 'H': case 'h': return 0.1925; // 19.25%
        default: return 0.10;
    }
}

// คำนวณรายได้สุทธิ
float calculateNetIncome(float gross, float deductionRate) {
    return gross * (1 - deductionRate);
}
