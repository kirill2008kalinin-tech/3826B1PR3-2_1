#include <stdio.h>
#include <stdlib.h>
typedef struct {
	char code[5];
	char name[101];
	int price;
	int disc;
    int amm;
} prod;
prod* MD1(int* ammount, prod* items)
{
    char nc[5], nn[101];
    int np, nd;
    printf("Enter new code (4 digits): ");
    while (1)
    {
        int f = 0;
        int i = 0;
        int g;
        while ((g = getchar()) != '\n' && g != EOF)
        {
            if (g >= '0' && g <= '9' && i >= 0 && i < 4)
            {
                nc[i++] = (char)g;
            }
            else
            {
                i = -1;
            }
        }

        if (i == 4)
        {
            for (int t = 0; t < *ammount; t++)
            {
                int tm = 0;
                for (int k = 0; k < 4; k++)
                {
                    if (nc[k] != items[t].code[k])
                    {
                        tm = 1;
                    }
                }
                if (tm == 0)
                {
                    f = 1;
                }
            }

            if (f == 0)
            {
                nc[4] = '\0';
                break;
            }
            printf("Error - Code already exists. Enter a new code: ");
        }
        else
        {
            printf("Error - Enter 4 digits: ");
        }
    }
    int j = 0;
    printf("Enter item name: ");
    while (1)
    {
        int i = 0;
        int g;
        while ((g = getchar()) != '\n' && g != EOF)
        {
            if (i >= 0 && i < 100)
            {
                nn[i++] = (char)g;
            }
            else
            {
                i = -1;
            }
        }
        if (i > 0)
        {
            nn[i] = '\0';
            j = i + 1;
            break;
        }
        printf("Error - Enter name shorter: ");
    }
    printf("Enter new price: ");
    while (1)
    {
        if (scanf_s("%d", &np) != 1 || getchar() != '\n')
        {
            while (getchar() != '\n');
            printf("Error - Enter valid price: ");
            continue;
        }
        if (np >= 0)
        {
            break;
        }
        printf("Error - Enter valid price: ");
    }

    printf("Enter new discount (1-50%%): ");
    while (1)
    {
        if (scanf_s("%d", &nd) != 1 || getchar() != '\n')
        {
            while (getchar() != '\n');
            printf("Error - Enter discount from 1 to 50%%: ");
            continue;
        }
        if (nd >= 1 && nd <= 50)
        {
            break;
        }
        printf("Error - Enter discount from 1 to 50%%: ");
    }
    prod* temp = (prod*)realloc(items, (*ammount + 1) * sizeof(prod));
    if (temp == NULL) return items;
    items = temp;

    prod nitem;
    for (int i = 0; i < 5; i++)
    {
        nitem.code[i] = nc[i];
    }
    for (int i = 0; i < j; i++)
    {
        nitem.name[i] = nn[i];
    }
    nitem.price = np;
    nitem.disc = nd;
    nitem.amm = 0;

    items[*ammount] = nitem;
    (*ammount)++;

    return items;
}
void MD2(const prod* items, int ammount, prod** recep, size_t* rct)
{
    printf("Enter code (4 digits): ");
    while (1)
    {
        char nc[5];
        int f = 0;
        int i = 0;
        int g;
        while ((g = getchar()) != '\n' && g != EOF)
        {
            if (g >= '0' && g <= '9' && i >= 0 && i < 4)
            {
                nc[i++] = (char)g;
            }
            else
            {
                i = -1;
            }
        }

        if (i == 4)
        {
            int y = -1;
            for (int t = 0; t < ammount; t++)
            {
                int tm = 0;
                for (int k = 0; k < 4; k++)
                {
                    if (nc[k] != items[t].code[k])
                    {
                        tm = 1;
                    }
                }
                if (tm == 0)
                {
                    f = 1;
                    y = t;
                }
            }

            if (f == 1)
            {
                int dup = 0;
                for (size_t j = 0; j < *rct; j++)
                {
                    int tm = 0;
                    for (int k = 0; k < 4; k++)
                    {
                        if (nc[k] != (*recep)[j].code[k])
                        {
                            tm = 1;
                        }
                    }
                    if (tm == 0)
                    {
                        (*recep)[j].amm++;
                        printf("Added: %s (x%d)\n", (*recep)[j].name, (*recep)[j].amm);
                        dup = 1;
                        break;
                    }
                }
                if (dup == 1) break;

                size_t nrct = *rct + 1;
                prod* tmp = (prod*)realloc(*recep, nrct * sizeof(prod));
                if (!tmp)
                {
                    return;
                }
                *recep = tmp;
                (*recep)[*rct] = items[y];
                (*recep)[*rct].amm = 1;
                *rct = nrct;

                printf("Added: %s (x1)\n", items[y].name);
                break;
            }
            else
            {
                printf("Error - Item not found. Enter code: ");
            }
        }
        else
        {
            printf("Error no code Enter 4 digits: ");
        }
    }
}
int main()
{
    size_t rct=0;
	int ammount = 5;
	prod* items = (prod*)malloc(ammount * sizeof(prod));
    if (!items) return 1;
	items[0] = (prod){ "0001", "Cheeze", 100, 20, 0 };
	items[1] = (prod){ "0002", "Milk",    50, 20, 0};
	items[2] = (prod){ "0003", "Cacao",  150,  0, 0 };
	items[3] = (prod){ "0004", "Apple",   15,  0 , 0};
	items[4] = (prod){ "0005", "Juice",   50, 10, 0 };
    prod* recep = NULL;
	int f = 1;
	while (f != 0)
	{
		int s=0;
		int f1 = 1;
		while (f1 !=0)
		{
            printf("You are making a receipt choose your mode : \n1 - add new item to the store\n2 - scan the item and give information about it\n3 - scan the item and add it to the receipt\n4 - show your receipt\n5 - generate final receipt\n");
            if (scanf_s("%d", &s) != 1 || getchar() != '\n')
            {
                printf("You typed something wrong try again\n");
                continue;
            }
			if (s == 1)
			{
                items = MD1(&ammount, items);
			}
            else if (s == 2)
            {
                printf("Enter code (4 digits): "); 
                while (1)
                {
                    char nc[5];
                    int f = 0;
                    int i = 0;
                    int g;
                    while ((g = getchar()) != '\n' && g != EOF)
                    {
                        if (g >= '0' && g <= '9' && i >= 0 && i < 4)
                        {
                            nc[i++] = (char)g;
                        }
                        else
                        {
                            i = -1;
                        }
                    }

                    if (i == 4)
                    {
                        int y;
                        for (int t = 0; t < ammount; t++)
                        {
                            int tm = 0;
                            for (int k = 0; k < 4; k++)
                            {
                                if (nc[k] != items[t].code[k])
                                {
                                    tm = 1;
                                }
                            }
                            if (tm == 0)
                            {
                                f = 1;
                                y = t;
                            }
                        }

                        if (f == 1)
                        {
                            nc[4] = '\0';
                            printf("Here is your information\n");
                            printf("%s %d %d\n", items[y].name, items[y].price, items[y].disc);
                            break;
                        }
                        else
                        {
                            printf("Error there is no item Enter code: ");
                        }
                    }
                    else
                    {
                        printf("Error invalid code Enter 4 digits: ");
                    }
                }
            }

			else if (s == 3)
			{
                MD2(items, ammount, &recep, &rct);

			}
			else if (s == 4)
			{
                printf("Here is your receipt\n");
                if (rct == 0)
                {
                    printf("Receipt is empty\n");
                }
                else
                {
                    for (int j = 0; j < rct; j++)
                    {
                        printf("%s %d %d %d%% %lf\n", recep[j].name, recep[j].price, recep[j].amm, recep[j].disc, recep[j].price * recep[j].amm * (100 - recep[j].disc) * 0.01);
                    }
                }
			}
			else if (s == 5)
			{
				int ch;
				int f2 = 1;
                printf("Here is your receipt\n");
                if (rct == 0)
                {
                    printf("The receeipt is empty\n");
                }
                double sum = 0;
                double sumd = 0;
                for (size_t j = 0; j < rct; j++)
                {
                    double it = recep[j].price * recep[j].amm;
                    double itd = it * (100 - recep[j].disc) * 0.01;
                    sum = sum +it;
                    sumd = sumd +itd;
                    printf("%s %d x%d %d%% %lf\n", recep[j].name, recep[j].price, recep[j].amm, recep[j].disc, itd);
                }
                printf("Total price: %lf\n", sum);
                printf("Final price: %lf\n", sumd);
				printf("Would you like to make another receipt or end the session?\n1 - new receipt\n2 - end\n");
				while (f2!=0)
				{
                    if (scanf_s("%d", &ch) != 1 || getchar() != '\n')
                    {
                        int c;
                        while ((c = getchar()) != '\n' && c != EOF);
                        printf("You typed something wrong try again\n");
                        continue;
                    }
                    if (ch == 1)
                    {
                        free(recep);
                        recep = NULL;
                        rct = 0;

                        f2 = 0;
                        f1 = 0;
                    }

					else if (ch ==2)
					{
						f2 = 0;
						f1 = 0;
						f = 0;
					}
					else
					{
						ch = 0;
						printf("You typed something wrong try again\n");
					}
				}
			}
			else
			{
				printf("you typed something wrong try again\n");
				s = 0;
			}
		}
	}
    free(recep);
    free(items);

	return 0;
}
