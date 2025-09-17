#include<iostream>
#include<utility>
#include <vector>
#include"sort.h"


template<class T1>
void insert_sort(std::vector<T1>& arr)
{
     
    for (int i = 1; i < arr.size(); i++) {
      
        T1 nowElement = arr[i];
        size_t j = i;
        for (; j > 0 && arr[j-1] > nowElement; --j) {
            arr[j] = arr[j - 1];
        }
        arr[j] = nowElement;
   }
}

template<class T1>
void insert_sort(std::vector<T1>& arr,unsigned int left,unsigned int right)
{
    for (unsigned int i = left + 1; i <= right; i++)
    {
        T1 now = arr[i];
        unsigned int j;
        for (j = i; j > left && arr[j - 1] > now; j--)
        {
            arr[j] = arr[j - 1];
        }
        arr[j] = now;
    }
}

template<class T>
void binaryInsert_sort(std::vector<T>& arr)
{
    for (int i = 1; i < arr.size(); i++) {
        int low = 0, high = i - 1;
        int mid = (high - low)/2 + low;
        T currElement = arr[i];

        while (low <= high) {
            if (arr[mid] > arr[i])high = mid - 1;
            else if (arr[mid] < arr[i]) low = mid + 1;
        }
        int j;
        for ( j = i; j >= low; j--) {
            arr[j] = arr[j - 1];
        }
        arr[j] = currElement;
    }
}

template<class T>
void shell_sort(std::vector<T>& arr)
{
    for (int gap = arr.size() / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < arr.size(); i++) {
            T currElement = arr[i];
            int j = i;
            for (; j >= gap && currElement < arr[j - gap]; j -= gap) {
                arr[j] = std::move(arr[j-gap]);
            }
            arr[j] = std::move(currElement);
        }
    }
}

template<class T3>
void select_sort(std::vector<T3>& arr)
{
    for (unsigned int i = 0; i <arr.size()-1; i++)
    {
        for (unsigned int j = i + 1; j < arr.size(); j++)
        {
            if (arr[j] < arr[i])
            {
                T3 temp = arr[j];
                arr[j] = arr[i];
                arr[i] = temp;
            }
        }
    }
}

template<class T4>
void bubble_sort(std::vector<T4>& arr)
{
    for (unsigned int i = 0; i < arr.size() - 1; i++)
    {
        for (unsigned int j = 0; j < arr.size() - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                T4 temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}



template<class T>                        
void quick_sort(std::vector<T>& arr)
{
    quick_sort(arr, 0, arr.size() - 1);
}

template<class T>
void quickSortM3D(std::vector<T>& arr)
{
    quickSortM3(arr, 0, arr.size() - 1);
}

template<class T>
void QuickSort(std::vector<T>& arr)
{
    QuickSort(arr, 0,  arr.size() - 1);
}

template<class T>
void QuickSort(std::vector<T>& arr, int left, int right)
{
    if (left < right) {
        int pivotPos = Partition(arr, left, right);
        QuickSort(arr, left, pivotPos - 1);
        QuickSort(arr, pivotPos+1, right);
    }
}

template<class T>
int Partition(std::vector<T>& arr, int left, int right)
{
    T element = arr[left];
    while (left < right) {
        while (left < right && arr[right] >= element)--right;
        arr[left] = arr[right];
        while (left < right && arr[left] <= element)++left;
        arr[right] = arr[left];

    }
    arr[left] = element;
    return left;
}

template<typename Object>
void mergeSort(std::vector<Object>& arr)
{
    std::vector<Object>TempArr(arr.size());
    mergeSort(arr, TempArr, 0, arr.size() - 1);
}

template<typename Object>
void mergeSort(std::vector<Object>& arr, std::vector<Object> TempArr, unsigned int left, unsigned int right)
{
    if (left < right)
    {
        unsigned int center = (left + right) / 2;
        mergeSort(arr, TempArr, left, center);
        mergeSort(arr, TempArr, center + 1, right);
        merge(arr, TempArr, left, center + 1, right);
    }
}

template<typename Object>
void merge(std::vector<Object>& arr, std::vector<Object> TempArr, unsigned int left, unsigned int rightPos, unsigned int rightEnd)
{
    unsigned int leftEnd = rightPos - 1;
    unsigned int tempPos = left;//左边部分
    unsigned int num_Elements = rightEnd - left + 1;//元素数量
    while (left <= leftEnd && rightPos <= rightEnd)
    {
        if (arr[left] <= arr[rightPos])TempArr[tempPos++] = std::move(arr[left++]);
        else TempArr[tempPos++] = std::move(arr[rightPos++]);

    }//交替放入临时数组

    //处理剩余元素
    while(left<=leftEnd)TempArr[tempPos++] = std::move(arr[left++]);
    while(rightPos<=rightEnd)TempArr[tempPos++] = std::move(arr[rightPos++]);
    //
    //还给原数组
    for (unsigned int i = 0; i < num_Elements; i++, rightEnd--)
        arr[rightEnd] = std::move(TempArr[rightEnd]);
}

template<typename Object>
void heapSort(std::vector<Object>& arr)
{
    for (long int i = arr.size() / 2 - 1; i >= 0; --i)
        percDown(arr, i, arr.size() );//建立堆

    for (long int j = arr.size() - 1; j > 0; --j)
        {
            std::swap(arr[0], arr[j]);
            percDown(arr, 0, j);//进行排序
        }
    
}

template<class T>
const T& median3(std::vector<T>& arr, int left, int right)
{
    //最大元素在最右边，最小元素在最左边，
    int center = (right - left) / 2 + left;
    if (arr[center] < arr[left])std::swap(arr[center], arr[left]);
    if(arr[right] < arr[left])std::swap(arr[right], arr[left]);
    if(arr[right] < arr[center])std::swap(arr[center], arr[right]);

    std::swap(arr[center], arr[right - 1]);
    return arr[right - 1];
}

template<class T>
void quickSortM3(std::vector<T>& arr, int left, int right) {
    if (left + 10 <= right) {
        const T pivot = median3(arr, left, right);
        int i = left;
        int j = right - 1;
        while (i < j) {
            while (arr[++i] < pivot) {}
            while (arr[++j] > pivot) {}
            if (i < j) {
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i], arr[right - 1]);

        quickSortM3(arr, left, i - 1);
        quickSortM3(arr, i + 1, right);
    }
    else insert_sort(arr, left, right);

}

template<class T>
 void quick_sort(std::vector<T>& arr,unsigned int left,unsigned int right)
{
     if (left + 10 <= right)
     {
         unsigned int tempLeft = left;
         unsigned int tempRight = right;
         T flag = arr[(tempLeft + tempRight) / 2];
         do
         {
             while (arr[tempLeft] < flag) tempLeft++;
             while (arr[tempRight] > flag) tempRight--;
             if (tempLeft <= tempRight)
             {
                 T temp = arr[tempLeft];
                 arr[tempLeft] = arr[tempRight];
                 arr[tempRight] = temp;
                 tempLeft++;
                 tempRight--;
             }
         } while (tempLeft <= tempRight);
         if (left < tempRight)quick_sort(arr, left, tempRight);
         if (tempLeft < right)quick_sort(arr, tempLeft, right);

     }
     else
     {
         insert_sort(arr, left, right);
     }
}


 template<typename Object>
 void percDown(std::vector<Object>& arr, long int pos, unsigned int size)
 {
     long int child;
     Object temp;
     for (temp = std::move(arr[pos]); leftChild(pos) < size; pos = child)
     {
         child = leftChild(pos);
         if (child != size - 1 && arr[child] < arr[child + 1])++child;
         if (temp < arr[child])arr[pos] = std::move(arr[child]);
         else break;
     }
     arr[pos] = std::move(temp);
 }
 template<typename Object>
 void radixSort(std::vector<Object>& arr)
 {
     Object max = getMax(arr);
     std::vector<std::vector<Object>>buckets(10);
     for (long int exp = 1; max / exp > 0; exp *= 10)
     {
         unsigned int n = arr.size();
         std::vector<Object> output(n+1);
         std::vector<Object> count(10, 0);
         // 统计每个位上数字的出现次数
         for ( int i = 0; i < n; ++i) {
             count[(arr[i] / exp) % 10]++;
         }
         // 将count数组累加，表示每个数字在排序后的数组中的位置
         for ( int i = 1; i < 10; ++i) {
             count[i] += count[i - 1];
         }
         // 从原数组中构建排序后的数组
         for ( int i = n - 1; i >= 0; --i) {
             output[count[(arr[i] / exp) % 10] - 1] = arr[i];
             count[(arr[i] / exp) % 10]--;
         }
         // 将排序后的数组赋值给原数组
         for ( int i = 0; i < n; ++i) {
             arr[i] = output[i];
         }
     }
 }
 template<typename Object>
 Object getMax(const std::vector<Object>& arr)
 {
     Object maxNum = arr[0];
     for (unsigned int i = 1; i < arr.size(); ++i) {
         if (arr[i] > maxNum)  maxNum = arr[i];
         
     }
     return maxNum;
 }
 template<class T2>
void showArr(std::vector<T2>& arr)
{
    for (unsigned int i = 0; i < arr.size(); i++)
    {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

inline unsigned int leftChild(unsigned int i)
{
    return i*2+1;
}
