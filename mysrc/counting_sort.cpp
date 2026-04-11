#include "counting_sort.h"
// 법위 체크와 에외 처리를 위한 라이브 러리
//예외 처리를 하는 이유 == 에러 메세지 없이 잘못된 결과를 내거나
//메모리의 잘못된 접근을 막기 위함
#include <stdexcept>

#include <vector>

std::vector<int> countingSort(const std::vector<int>& A, int maxval){

//out of range check
if(A.empty()){
    return{};
}
if(maxval < 0){
    throw std::invalid_argument("countingsort : maxval은 음수가 되어야 함");
}
for (int v : A){
    if(v < 0 || v > maxval){
        throw std::invalid_argument("countingsort : 값이 할당된 메모리의 범위를 벗어남 [0, maxval]");
    }
}

//size_t == 크기 및 개수가 인덱스 처럼 0 이상의 정수
//부호가 없는 정수 타입 
//인덱스에서 음수를 표현 할 필요가 없기 때문에 사용 
//실행 중 vector가 바뀔 수 있기에 그거에 대응하기 위해 size_t를 사용
const size_t k = static_cast<size_t>(maxval) + 1;
std::vector<int> count(k, 0);



// 입력 A에 있는 각 숫자 v가 몇 번 나왔는지 확인
//정방향 루프 == 값이 계속 커지기 때문에 음수가 되지 않아 size_t라는 자료형이 사용가능함
//inn v : A == int v = 0; v < A.size(); v++:
//여기서 count의 번호마다 1씩 더함
//배열 A에 같은 값이 나오면 count[v] + 1
//무조건 같은 값이 나오면 +1이 되는 구조 
for (int v : A){
    ++count[static_cast<size_t>(v)];
}

//위세서 나온 값들을 누적해서 정확한 위치를 찾기 위함
//누적합을 사용하는 이유는 안정적인 배열의 정렬을 위함 
//여기서 배열의 끝 위치를 알게 됨
//count 배열의 번호 마다의 누적합 구함
for(size_t i = 1; i < k; i++){
    count[i] += count[i-1];
}

//output == vector 변수 중 하나 
//A 길이의 벡터를 생성하고 이 벡터에 정렬된 결과를 저장
std::vector<int> output(A.size());

//반대로 역방향 루프에서 size_t를 사용하면 음수가 없는 자료형이기 때문에 언더플로우 가능성 있음
//따라서 int 타입을 사용하여 언더플로우 방지
//A의 마지막 번호에서 0번까지 스캔
for (int index = static_cast<int>(A.size()) - 1 ; index >= 0; index--){
    
    //인덱스의 크기는 배열 A의 크기
    //static_cast<size_t>(index) == index를 size_t 타입으로 변환
    //배열에는 size_t를 사용한 이유는 배열의 번호에는 음수가 존재할 수 없기 때문 
    //v == A의 가장 마지막 번호의 값
    const int v = A[static_cast<size_t>(index)];
    //output 배열에 값을 넣어주기 위한 위치
    //그러면 pos도 output의 마지막 배열의 번호가 됨
    const size_t pos = static_cast<size_t>(v);
    
    //count[pos] -1 == A[index]의 위치
    const int dest = count[pos]-1;
    //output[static_cast<size_t>(dest)] == A[index] = v
    //사실상 여기서 정렬이 되네 
    output[static_cast<size_t>(dest)] = v;
    //count[pos]에서 -1을 했으니까 그러면
    //이미 하나의 숫자가 정렬이 된거니까 다음 숫자가 정렬이 되려면 
    //-1을 해줘야 함
    //왜냐 -1 을 안 해주면 같은 번호를 가리킬 수 있기 때문
    count[pos] = dest;
}
return output;
}
