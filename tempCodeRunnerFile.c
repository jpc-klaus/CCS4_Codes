void displayAll(Pet pets[], int num)
{
    clearSystem();
    if (num == 0)
    {
        printf("No pet records available.\n");
    }
    else
    {
        printf("\nAll Pet Records:\n");

        // Print headers for each attribute
        printf("Pet ID               |");
        for (int i = 0; i < num; i++)
        {
            printf(" %10d |", pets[i].petNumber);
        }
        printf("\n");

        printf("Pet Type             |");
        for (int i = 0; i < num; i++)
        {
            printf(" %-10s |", pets[i].petType);
        }
        printf("\n");

        printf("Pet Breed            |");
        for (int i = 0; i < num; i++)
        {
            printf(" %-10s |", pets[i].petBreed);
        }
        printf("\n");

        printf("Age Group            |");
        for (int i = 0; i < num; i++)
        {
            printf(" %-10s |", pets[i].ageGroup);
        }
        printf("\n");

        printf("Selling Price        |");
        for (int i = 0; i < num; i++)
        {
            printf(" P%-9.2f |", pets[i].sellingPrice);
        }
        printf("\n");

        printf("Amount               |");
        for (int i = 0; i < num; i++)
        {
            printf(" %-10d |", pets[i].amount);
        }
        printf("\n");

        printf("------------------------------------------------\n");
    }
    
    printf("Press any key to continue...");
    getchar();

    while (getchar() != '\n');

    clearSystem();
    return;
}