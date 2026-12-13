#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

#define N 100

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
double max_abs_not_equal(double* ptr_array, int n, double a);
double diff_max_min(double* ptr_array, int k, int l);

int main()
{
    double array[N];
    int size, choice, begin, end, idx, k, l;
    double elem, sum, res_diff, res_max_abs, a_val;

    setlocale(LC_CTYPE, "RUS");

    printf("Ââåäèòå ðàçìåð ìàññèâà (1..%d): ", N);
    if (scanf("%d", &size) != 1 || size < 1 || size > N)
    {
        printf("Îøèáêà: íåâåðíûé ðàçìåð ìàññèâà\n");
        return 0;
    }

    full_elements(array, size);

    do
    {
        printf("\n===== ËÀÁÎÐÀÒÎÐÍÀß ÐÀÁÎÒÀ 14 =====\n");
        printf("1 - Çàäàíèå 1 (Çàïîëíåíèå, ïå÷àòü, îáðàáîòêà)\n");
        printf("2 - Çàäàíèå 2 (Ñóììà íà èíòåðâàëå è ïîèñê ýëåìåíòà)\n");
        printf("3 - Çàäàíèå 3 (Âàðèàíò 9: Max ïî ìîäóëþ, íå ðàâíûé A)\n");
        printf("4 - ÄÇ (Âàðèàíò 21: Ðàçíèöà max è min â [K; L])\n");
        printf("0 - Âûõîä\n");
        printf("Âûáåðèòå ïóíêò: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            printf("\nÈñõîäíûé ìàññèâ:\n");
            full_elements(array, size);
            put_elements(array, size);

            printf("\nÏðåîáðàçîâàííûé ìàññèâ:\n");
            calc_elements(array, size);
            put_elements(array, size);
            break;

        case 2:
            printf("\nÂâåäèòå èíäåêñû begin è end (0..%d): ", size - 1);
            if (scanf("%d %d", &begin, &end) != 2 || end >= size || begin > end)
            {
                printf("Îøèáêà: íåâåðíûå ãðàíèöû èíäåêñîâ\n");
            }
            else
            {
                sum = sum_elements(array, begin, end);
                printf("Ñóììà ýëåìåíòîâ îò %d äî %d: %.4lf\n", begin, end, sum);
            }

            printf("Ââåäèòå çíà÷åíèå ýëåìåíòà äëÿ ïîèñêà: ");
            scanf("%lf", &elem);
            idx = find_element(array, size, elem);
            if (idx == -1)
                printf("Ýëåìåíò íå íàéäåí (-1)\n");
            else
                printf("Èíäåêñ íàéäåííîãî ýëåìåíòà: %d\n", idx);
            break;

        case 3:
            printf("\nÂâåäèòå ÷èñëî A: ");
            scanf("%lf", &a_val);

            full_elements(array, size);

            res_max_abs = max_abs_not_equal(array, size, a_val);
            if (res_max_abs == 0.0)
            {
                printf("Íå íàéäåíî ýëåìåíòîâ, íå ðàâíûõ %.4lf\n", a_val);
            }
            else
            {
                printf("Ìàêñèìàëüíîå ïî ìîäóëþ çíà÷åíèå: %.4lf\n", res_max_abs);
            }
            break;

        case 4:
            printf("\nÂâåäèòå ãðàíèöû äèàïàçîíà K è L (îò 0 äî %d): ", size - 1);
            if (scanf("%d %d", &k, &l) != 2 || k < 0 || l >= size || k > l)
            {
                printf("Îøèáêà: íåâåðíûé äèàïàçîí èíäåêñîâ\n");
            }
            else
            {
                full_elements(array, size);
                res_diff = diff_max_min(array, k, l);
                printf("Ðàçíèöà ìåæäó max è min â [%d; %d]: %.4lf\n", k, l, res_diff);
            }
            break;

        case 0:
            printf("Çàâåðøåíèå ðàáîòû.\n");
            break;

        default:
            printf("Îøèáêà: íåâåðíûé ïóíêò ìåíþ.\n");
            break;
        }
    } while (choice != 0);
    return 0;
}

double* full_elements(double* ptr_array, int n)
{
    int i;
    double x, h;
    double start = 2.0, end = 4.0;

    h = (n > 1) ? ((end - start) / (n - 1)) : 0.0;
    for (i = 0; i < n; i++)
    {
        x = start + i * h;
        ptr_array[i] = pow(x, 3) + 3.0 * pow(x, 2) - 3.0;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("array[%2d] = %8.4lf\n", i, ptr_array[i]);
    }
    return 0;
}
    double* calc_elements(double* ptr_array, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (i % 2 == 0)
        {
            ptr_array[i] = 1.0;
        }
    }
    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end)
{
    int i;
    double s = 0.0;
    for (i = begin; i <= end; i++)
    {
        s += ptr_array[i];
    }
    return s;
}

int find_element(double* ptr_array, int n, double element)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (fabs(ptr_array[i] - element) < 0.0001)
        {
            return i;
        }
    }
    return -1;
}

double max_abs_not_equal(double* ptr_array, int n, double a)
{
    int i;
    double max_abs = 0.0;
    int found = 0;

    for (i = 0; i < n; i++)
    {
        if (fabs(ptr_array[i] - a) > 0.0001)
        {
            double current_abs = fabs(ptr_array[i]);
            if (!found || current_abs > max_abs)
            {
                max_abs = current_abs;
                found = 1;
            }
        }
    }

    if (!found) return 0.0;
    return max_abs;
}

double diff_max_min(double* ptr_array, int k, int l)
{
    int i;
    double min_val = ptr_array[k];
    double max_val = ptr_array[k];

    for (i = k; i <= l; i++)
    {
        if (ptr_array[i] < min_val) min_val = ptr_array[i];
        if (ptr_array[i] > max_val) max_val = ptr_array[i];
    }
    return max_val - min_val;
}
