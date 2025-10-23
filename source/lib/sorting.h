/*!
 * Several types of sorting algorithms that work on a data range.
 * @author Somebody
 * @date May 1st, 2023. 
 * @file sorting.h
 */

#ifndef SORTING_H
#define SORTING_H

#include <sstream>
using std::ostringstream;
#include <iterator>
using std::next;
using std::ostream_iterator;
#include <functional>
using std::function;
using std::less;
#include <vector>
using std::vector;
#include <array>
using std::array;
#include <algorithm>
using std::copy;
using std::for_each;
using std::max_element;
#include <cmath>
using std::pow;
#include <string>
using std::string;
using std::to_string;


#include <iostream> // meio inútil usado só para debugar mesmo

namespace sa { // sa = sorting algorithms
/// Prints out the range to a string and returns it to the client.

/*!
  @brief Creates a string representing an array.

  @tparam FwrdIt Iterator to the range.
  
  @param first Pointer to the first element of the array.
  @param last Pointer to the end of the array(last element + 1).
  
  @return String representing the input array.

*/
template <typename FwrdIt> 
std::string to_string(FwrdIt first, FwrdIt last) {
  std::ostringstream oss;
  oss << "[ ";
  while (first != last) {
    oss << *first++ << " ";
  }
  oss << "]";
  return oss.str();
}
/*!
  @brief Binary search for the first element "more than" the target in a range

  @tparam value_type Number type template.

  @param first Pointer to the first element of the range (inclusive).
  @param last Pointer to the last element of the range (exclusive).
  @param value Target value wich we will compare with.

  @return Pointer to the first element "more than" the target.
*/
template <typename value_type, typename compare>
value_type * ubound( value_type * first, value_type * last, value_type value, compare cmp)
    {
        while(first<last){
            value_type *mid=first + (last - first)/2;
            //mid é maior do que o valor
            if(cmp(*mid, value)){
                first=mid+1;
            }
            //mid é menor
            else if(cmp(value, *mid)){
                last=mid;
            }
            //mid é o valor
            else
            {
                first=mid+1;
            }
        }
        return first; // STUB
    }
//{{{ RADIX SORT
/*!
 * This function implements the Radix Sorting Algorithm based on the **less
 * significant digit** (LSD).
 *
 * @note There is no need for a comparison function to be passed as argument.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * 
 * @tparam DataType The type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */

template <typename DataType, typename Compare>
void radix(DataType* first, DataType* last, Compare cmp){
  size_t n_digits{0};
  DataType* FFirst = first;
  while(FFirst != last){
    DataType i = *FFirst;
    size_t curr_digits{0};
    while(i>0){
      curr_digits++;
      i/=10;
    }
    if(curr_digits>n_digits) n_digits = curr_digits;
    FFirst = std::next(FFirst);
  }
// conta a quantidade de dígitos.
  std::vector<DataType> buckets[10];
// Cria os Buckets;
  for (size_t i{0}; i < n_digits; ++i) {
    DataType off = 1;
    for(DataType j = 0; j<i; j++){  
      off*=10;
    }
    FFirst = first;
    while(FFirst != last){
      DataType digit = (*FFirst / off) % 10;
      buckets[digit].push_back(*FFirst);
      FFirst = std::next(FFirst);
    }
    FFirst = first;
    for(std::vector<DataType> &bck : buckets){
      for(DataType n : bck){
        *FFirst = n;
        FFirst = std::next(FFirst);
      }
      bck.clear();
    }
  } 
}

//}}} RADIX SORT

//{{{ INSERTION SORT
/*!
 * This function implements the Insertion Sorting Algorithm making use of binary search for insertion.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType The type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
/// Implementation of the Insertion Sort algorithm.
template <typename DataType, typename Compare>
void insertion(DataType *first, DataType *last, Compare cmp) {
  DataType* slow=first+1;
  DataType* fast=slow+1;
  while(fast != last){
    if(cmp(*fast, *slow)){
      DataType* temp=ubound(first, slow, *fast, cmp);
      //empurrar os elementos
      while(temp!=slow){
        std::iter_swap(temp, fast);
        temp++;
      }
    }
    slow++;
    fast++;
  }
}
//}}} INSERTION SORT

//{{{ SELECTION SORT

/*!
 * This function implements the Selection Sorting Algorithm.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType the type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Compare>
//procurar o menor e substituir pelo atual
void selection(DataType *first, DataType *last, Compare cmp) {
  while(first!=last){
    DataType* fast=first;
    DataType* menor=first;
    while(fast!=last){
      if(cmp(*fast, *menor)){
        menor = fast;
      }
      fast++;
    }
    std::iter_swap(menor, first);
    first++;
  }
}
//}}} SELECTION SORT

//{{{ BUBBLE SORT
/*!
 * This function implements the Bubble Sorting Algorithm.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType the type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Compare>
void bubble(DataType *first, DataType *last, Compare cmp) {
  while(last!=first){
    DataType* runner = first;
    //DataType* fast = first+1;
    while(runner!=last-1){
      if(cmp(*(runner+1), *runner)){
        std::iter_swap(runner+1, runner);
      }
      runner++;
    }
    last--;
  }
}
//}}} BUBBLE SORT

//{{{ SHELL SORT
/*!
 * This function implements the Shell Sorting Algorithm dividing the gap two.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType the type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Compare>
void shell(DataType *first, DataType *last, Compare cmp) {
  int n = last-first;
  for(int gap = (n)/2; gap>0; gap/=2){
    for(int i=gap; i<n; ++i){
      DataType temp = *(first + i);
      int j;
      for(j = i; j >= gap && cmp(temp, *(first + (j-gap))); j -= gap){
        *(first + j) = *(first + j - gap);
      }
      *(first + j) = temp;
    }
  }
}
//}}} SHELL SORT

//{{{ MERGE SORT
/*!
 * This function implements the Merge Sorting Algorithm.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType the type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
template <typename DataType, typename Compare>
void merge(DataType *first, DataType *last, Compare cmp) {
  int size=last-first;
  DataType* mid=first+(last-first)/2;
  if(size>=2){
    //print_array_selan(">>Intermediate array: ", first, last);
    merge(first, mid, cmp);
    merge(mid, last, cmp);

    DataType* mid = first+(last-first)/2;
    DataType* og_runner = first;
    DataType* left = new DataType[mid-first];
    //DataType* l_first=left;
    DataType* l_last=left+(mid-first);

    DataType* right = new DataType[last-mid];
    //DataType* r_first=right;
    DataType* r_last=right+(last-mid);
    
    std::copy(first, mid, left);
    std::copy(mid, last, right);

    DataType* l_runner=left;
    DataType* r_runner=right;
    //print_array_selan(">>>Merging: ", l_first, l_last);
    //print_array_selan(" with: ", r_first, r_last);
    while(og_runner!=last){
      if(l_runner==l_last){
        std::copy(r_runner, r_last, og_runner);
        break;
      }
      else if(r_runner==r_last){
        std::copy(l_runner, l_last, og_runner);
        break;
      }
      *og_runner++ = cmp(*l_runner, *r_runner) ? *l_runner++ : *r_runner++;
  }
  delete[] right;
  delete[] left;
  }
}
//}}} MERGE SORT

//{{{ QUICK SORT
/*!
 * This function implements the Quick Sorting Algorithm.
 *
 * @param first Pointer/iterator to the beginning of the range we wish to sort.
 * @param last Pointer/iterator to the location just past the last valid value
 * of the range we wish to sort.
 * @param cmp the comparison function that returns true if the first element is *less* than the
 * second.  
 * 
 * @tparam DataType the type of object we need to sort.
 * @tparam Compare A Comparator type function tha returns true if first
 * argument is less than the second argument.
 */
/// Quick sort implementation.
template <typename DataType, typename Compare>
void quick(DataType *first, DataType *last, Compare cmp) {
  if(std::distance(first, last)<=1){
    return;
  }
  else{
    DataType* mid = std::distance(first, last)/2 + first;
    if(cmp(*mid, *first)){
        std::iter_swap(first, mid);
    }
    if(cmp(*std::prev(last), *first)){
        std::iter_swap(first,std::prev(last));
    }
    if(cmp(*std::prev(last),  *mid)){
        std::iter_swap(mid,std::prev(last));
    }
    std::iter_swap(mid, std::prev(last));
    
    DataType* q;  
    DataType* pivot=last-1;
    DataType* slow=first;
    DataType* fast=first;
    pivot = std::prev(last);
    while(fast!=pivot){
      if(!cmp(*pivot, *fast)){
          std::iter_swap(slow, fast);
          slow++;
          //std::cout << "CONDICAO\n";
      }
      fast++;
    //print(first, last); std::cout << "\n";
    }
    std::iter_swap(slow, pivot);
    q = slow; 
    quick(first, q, cmp);
    quick(q+1, last, cmp);
  }
}
//}}} QUICK SORT
}; // namespace sa

#endif // SORTING_H

