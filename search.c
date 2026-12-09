#include "search.h"

/* TODO 1: bad-character дүрмийн right хүснэгтийг байгуул.
 * Байхгүй байт бүрт -1; байвал хамгийн сүүлийн индексийг хадгална.
 * Зорилт: O(256+m) хугацаа.
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    // pattern - хайх тэмдэгт мөрийн эхлэл заах pointer
    // m       - pattern-ийн урт
    // right   - тэмдэгт бүрийн хамгийн баруун талын индексийг хадгалах хүснэгт
    // c || current - одоо явж байгаа нь    
    for (size_t c = 0; c < 256; ++c)//array ehnees suulruu ni loopleed
        right[c] = -1; //bugdiig ni baihgui geed oruulchihna;

    for (size_t i = 0; i < m; i++)  //array ehnees suulruu ni dahij loopleed
    {
        right[pattern[i]] = (ptrdiff_t)i; //
        //pattern[]=play bailaa gehed
        // i = 0: right['p'] = 0;
        // i = 1: right['l'] = 1;
        // i = 2: right['a'] = 2;
        // i = 3: right['y'] = 3;
        //bolnoo gesn ug;
    }
}

/* TODO 2: Boyer-Moore-ийн bad-character хувилбарыг хэрэгжүүл.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - Pattern-ийг баруунаас зүүн тийш харьцуулна.
 * - Үл таарсан тэмдэгт болон right хүснэгтээр шилжилтээ тооцно.
 * - Алхам үргэлж эерэг байна; size_t-ийн хасалт/нэмэлтийн хязгаарыг
 *   шалгана. m>n үед n-m гэж тооцохоос өмнө буцна.
 * - Бүтэн match бүрт emit(start, context) дуудна. Давхцсан олдцыг
 *   хадгалахын тулд бүтэн match-ийн дараа нэг байрлалаар шилжинэ.
 *
 * Энэ лабораторид good-suffix дүрэм шаардахгүй.
 * Бэлтгэл O(256+m), хайлтын хамгийн муу хугацаа O(n*m).
 * Нэмэлт санах ой O(256). Emit-ийн өөрийн ажлыг хугацаанд оруулаагүй.
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    ptrdiff_t right[256];
    // Бэлтгэл O(256+m), хайлтын хамгийн муу хугацаа O(n*m).
    // Нэмэлт санах ой O(256)
     if (pattern == NULL || emit == NULL || m == 0 ||
        m > (size_t)PTRDIFF_MAX || (n > 0 && text == NULL)) {
        return SEARCH_BAD_ARGUMENT;
    }
    if (m > n){
    return SEARCH_OK;
    } 

    bm_build_rightmost(pattern, m, right);
    size_t current = 0; //loop haana yvjiga ni
    ptrdiff_t skip, temp, mismatch_position; //skip - hedeer unjih
    //temp - loigomjtoi
    //mismatch_position - heddeh temdegted zuruu uusch bga ni;
    //skip = mismatch_position - right[textiin haana yvjiga hedden temdegt zursun bee]
    while (current <= n - m)
    {
        temp = (ptrdiff_t)m - 1;
        //barunas zuunruu temdegtee haritsuulna
        while (temp >= 0 &&
               pattern[temp] == text[current + temp]){
                temp--;
            }
        if (temp < 0){
            //buh temdegt taarsan
            if (emit(current, context) != 0)
                return SEARCH_OUTPUT_ERROR;
            current++;
        }
        else
        {
            //taaraagui temdegtes hamarch shift tootsno
            mismatch_position = temp;
            skip = mismatch_position-right[text[current + mismatch_position]];
            if (skip < 1)
                skip = 1;
            current = current+(size_t)skip;
        }
    }
    return SEARCH_OK;
}