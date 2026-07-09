#include <stdio.h>

int isPalindrome(int arr[], int n) {
    int left = 0, right = n - 1;

    while (left < right) {
        if (arr[left] != arr[right])
            return 0;   // NOT palindrome
        left++;
        right--;
    }
    return 1; // palindrome
}

int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    if (isPalindrome(arr, n))
        printf("The array is a palindrome.\n");
    else
        printf("The array is NOT a palindrome.\n");

    return 0;
}
