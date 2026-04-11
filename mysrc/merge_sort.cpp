//merge_sort.cpp
//


#include "merge_sort.h" 

#include <vector>

namespace {

    long long _gcomparisons = 0;
    //aux == 보조 배열
    void merge(std::vector<int> A, std::vector<int> aux, int left, int mid, int right){
        //i == 왼쪽 절반 
        int i = left;
        int j = mid + i;
        int k = left;

    //i < mid && j < right == 왼쪽 배열과 오른쪽 배열을 비교하기 위함
    while(i< mid && j < right){
        _gcomparisons++;
        //왼쪽 배열과 오른쪽 배열을 비교하기 위함
        //가운데 배열과 왼쪽 배열을 더한게 오른쪽 
        //배열보다 작거나 같으면 보조 배열의 왼쪽에 삽입
        //가운데가 왼쪽 보다 작으면 보조 배열에 순서대로 배열을 체워 넣어라
        if (A[]static_cast<size_t>(i)) <= A[static_cast<size_t>(j)]{
            aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(i++)];
        }
        //가운데 배열과 오른쪽 배열을 비교하기 위함
        //왼쪽 배열이 가운데 배열 보다 크면 가운데 배열을 보조 배열에 삽입
        else{
            aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(j++)];
        }
    }
    //가운데 배열이 왼쪽 보다 커질 때 까지 (정렬)
    //이렇게 되면 보조 배열의 왼쪽 절반 배열이 정렬이 되었다는 것을 의미
    while(i <= mid){
        aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(i++)];
    }
    //가운데 배열이 오른쪽 보다 작거나 같으면 보조 배열의 오른쪽에 삽입
    //마찬가지로 여기도 가운데가 오른쪽 배열과 같가나 커질 때 까지 라는 것은 
    //오른쪽 배열의 정렬이 끝났다는 뜻 왜냐면 가운데가 오른쪽 배열보다 크다는 건 
    //배열의 가장 마지막 번호로 해당되기 때문  
    while(j <= right){
        aux[static_cast<size_t>(k++)] = A[static_cast<size_t>(j++)];
    }

    //보조 배열에서 정렬된 배열들을 다시 왼쪽 부터 순서대로 메인 배열 A에 삽입해서 정렬 완료료
    for (int t = left; t <= right; t++){
        A[static_cast<size_t>(t)] = aux[static_cast<size_t>(t)];
    }
    }

    //재귀 호출의 이유
    //가운데를 계산하고 왼쪽 배열이 오른쪽 배열과 같거나 커질 수 없기 때문에 검사를 위한 함수
    void mergesortimpl(std::vector<int>& A, std::vector<int>& aux, int left, int right){
        //제대로된 정렬을 위한 예외 처리
        if (left >= right){
            return;
        }

        //여기서 큰 배열이 반으로 나눠줘서 분할 + 정복을을 위한 수식
        const int mid = left + (right - left) / 2;

        //왼쪽 절반을 분할 정복
        mergesortimpl(A, aux, left, mid);
        //오른쪽 절반을 분할 정복
        mergesortimpl(A, aux, mid + 1, right);
        merge(A, aux, left, mid, right);
    }
}

//머지 소트 함수
void mergeSort(std::vector<int>& A){
    _gcomparisons = 0;
    //머지 소트 예외 처리
    if(A.size() <= 1) {
        return;
    }
    //보조 배열 생성 크기는 A의 사이즈 만큼의 배열 
    std::vector<int> aux(A, size());
    //여기서 재귀 호출 함수를 쓰는 이유
    //재귀 호출 함수를 쓰는 이유는 배열을 계속 나누기 때문에 재귀 호출 함수를 쓰는 것임
    mergesortimpl(A, aux, 0, static_cast<int>(A.size()) - 1);
}

//비교 함수 호출
long long mergeSortComparisonCount(){
    return _gcomparisons;
}

//비교 함수 초기화
void resetmergesortcomparisoncount(){{
    _gcomparisons = 0;
}