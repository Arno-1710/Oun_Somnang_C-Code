#include <stdio.h>

int countVowels(const char* str){
int count = 0;
char c;
while (*str != '\0')
{
    
    if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'){
        count ++;
    }
    str ++;
}
return count;
}
int main(){
    int number = countVowels("who is the bEst?");  // Returns 4 (w, i, e, e)
    printf("Vowel count: %d\n", number);          // Output: Vowel count: 4
}
#include <stdio.h>
int countVowels(const char* str){ int size = 0;
char vowels;
while((vowels = *str++) != '\0'){
if(*str == 'a' || *str == 'e' || *str == 'i' || *str == 'o' || *str == 'u'
|| *str == 'A' || *str == 'E' || *str == 'I' || *str == 'O' || *str == 'U'){ size++;
}
}
return size;
}
int main(){
char str[100]; printf("Enter your text : ");
fgets(str, sizeof(str), stdin); int size = countVowels(str);
printf("The number of vowels in the string are: %d\n", size); return 0;
}
