/* pointerEaxm33.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>     /* size_t, ptrdiff_t */

/* =============================
   구조체 정의 (연결 리스트 예시)
   ============================= */
typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* 구분선 */
static void hr(const char *title) {
    printf("\n-------------------- %s --------------------\n", title);
}

/* 안전 주소 출력 */
static void print_addr(const char *label, const void *p) {
    printf("%-32s %p\n", label, p);
}

/* 1) 직접/간접 접근 + 주소 관계 */
static void direct_indirect_access_demo(void) {
    int a;
    int *p;

    hr("1) 직접/간접 접근과 주소 관계");

    a = 42;
    p = &a;

    printf("[값] a=%d, *p=%d\n", a, *p);
    print_addr("[주소] &a", (void*)&a);
    print_addr("[주소] p (= &a)", (void*)p);
    print_addr("[주소] &p (포인터 변수 자체의 주소)", (void*)&p);

    /* 간접 쓰기 → 원본 반영 */
    *p = 77;
    printf("[간접 쓰기 후] a=%d, *p=%d\n", a, *p);
}

/* 2) 배열과 포인터 (C90 확장판) */
static void array_pointer_demo(void) {
    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;   /* arr → &arr[0] 로 decay */
    int i;

    hr("2) 배열과 포인터 (arr vs &arr, 연산/크기/거리)");

    /* 베이스 */
    printf("[값] *p=%d, arr[0]=%d\n", *p, arr[0]);
    print_addr("[주소] p (=&arr[0])", (void*)p);
    print_addr("[주소] &p (포인터 변수의 주소)", (void*)&p);
    print_addr("[주소] arr (식에서 int*로 decay)", (void*)arr);
    print_addr("[주소] &arr[0]", (void*)&arr[0]);
    print_addr("[주소] &arr (타입: int (*)[5])", (void*)&arr);

    /* 크기 비교 */
    printf("\n[sizeof]\n");
    printf("sizeof(arr)  = %zu  (배열 전체 바이트)\n", sizeof(arr));
    printf("sizeof(*arr) = %zu  (int 한 칸 크기)\n", sizeof(*arr));
    printf("sizeof(p)    = %zu  (포인터 자체 크기)\n", sizeof(p));

    /* 포인터 연산 차이 */
    printf("\n[포인터 연산]\n");
    printf("(arr+1)  = %p (int 한 칸: %zu바이트 증가)\n",
           (void*)(arr + 1), sizeof(*arr));
    printf("(&arr+1) = %p (배열 전체 크기: %zu바이트 증가)\n",
           (void*)(&arr + 1), sizeof(arr));

    /* 인덱스별 값/주소 */
    printf("\n[인덱스별 값/주소]\n");
    for (i = 0; i < 5; i++) {
        printf("i=%d | 값: arr[%d]=%d, *(p+%d)=%d | 주소: &arr[%d]=%p, (p+%d)=%p\n",
               i, i, arr[i], i, *(p+i), i, (void*)&arr[i], i, (void*)(p+i));
    }

    /* 요소 간 거리(요소 단위) */
    printf("\n[요소 간 거리: ptrdiff_t (요소 단위)]\n");
    for (i = 1; i < 5; i++) {
        ptrdiff_t diff = (&arr[i] - &arr[i-1]); /* int 요소 단위 */
        printf("(&arr[%d] - &arr[%d]) = %td (요소)\n", i, i-1, diff);
    }

    /* 바이트 단위 거리 (간단 출력: unsigned long 사용) */
	printf("\n[바이트 단위 거리]\n");
	for (i = 1; i < 5; i++) {
	    ptrdiff_t bytes =
	        (const char*)&arr[i] - (const char*)&arr[i-1];  /* 바이트 단위 */
	    /* C90 printf에는 %td가 없으니 long으로 캐스팅해서 출력 */
	    printf("i=%d | 주소차 = %ld 바이트\n", i, (long)bytes);
	}

    /* 순회(값) */
    printf("\n[배열 순회 값 출력] ");
    for (i = 0; i < 5; i++) printf("%d ", *(p + i));
    printf("\n");
}

/* 3) 구조체 포인터(->) 기본 / 정적 노드 */
static void struct_pointer_demo(void) {
    Node n1, n2;
    Node *p;

    hr("3) 구조체 포인터(->) 기본 / 정적 노드");

    n1.data = 111;
    n2.data = 222;
    n1.next = &n2;
    n2.next = NULL;

    p = &n1;

    printf("[값] n1.data=%d, n1.next->data=%d\n", n1.data, n1.next->data);
    print_addr("[주소] &n1", (void*)&n1);
    print_addr("[주소] &n2", (void*)&n2);
    print_addr("[주소] n1.next (=&n2)", (void*)n1.next);
    print_addr("[주소] p (=&n1)", (void*)p);

    /* (*p).next 와 p->next 동일성 */
    printf("[동일] (*p).next == p->next ? %s\n",
           ((*p).next == p->next) ? "true" : "false");
}

/* 연결 리스트 앞삽입: 이중 포인터 사용 예 */
static void push_front(Node **head, int v) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (!node) return;
    node->data = v;
    node->next = *head;
    *head = node;
}

static void list_free(Node **head) {
    Node *cur = *head;
    while (cur) {
        Node *nx = cur->next;
        free(cur);
        cur = nx;
    }
    *head = NULL;
}

static void struct_pointer_pp_demo(void) {
    Node *head = NULL;
    Node *cur;

    hr("3-보강) 이중 포인터(Node**)로 head 갱신");

    print_addr("[초기] head", (void*)head);
    print_addr("[초기] &head (포인터 변수의 주소)", (void*)&head);

    /* 앞 삽입 3회 */
    push_front(&head, 30);
    push_front(&head, 20);
    push_front(&head, 10);

    printf("[삽입 후 순회]\n");
    for (cur = head; cur; cur = cur->next) {
        print_addr("  노드 주소", (void*)cur);
        printf("  값: %d, next: %p\n", cur->data, (void*)cur->next);
    }

    list_free(&head);
    print_addr("[free 후] head(NULL 기대)", (void*)head);
}

/* 4) 동적 메모리: malloc/calloc/realloc */
static void dynamic_memory_demo(void) {
    int n = 4;
    int newn = 8;
    int *buf;
    int *zero;
    int *tmp;
    int i;

    hr("4) 동적 메모리 (malloc → calloc → realloc)");

    buf = (int*)malloc(n * sizeof(int));
    if (!buf) return;

    for (i = 0; i < n; i++) buf[i] = (i + 1) * 100;

    printf("[malloc] buf 요소: ");
    for (i = 0; i < n; i++) printf("%d ", buf[i]);
    printf("\n");
    print_addr("[malloc] buf", (void*)buf);

    /* calloc 예: 0으로 초기화 */
    zero = (int*)calloc(n, sizeof(int));
    if (zero) {
        printf("[calloc] zero 요소: ");
        for (i = 0; i < n; i++) printf("%d ", zero[i]);
        printf("\n");
        print_addr("[calloc] zero", (void*)zero);
    }

    /* realloc: 크기 확장 (주소가 바뀔 수 있음) */
    tmp = (int*)realloc(buf, newn * sizeof(int));
    if (tmp) {
        buf = tmp;
        for (i = n; i < newn; i++) buf[i] = (i + 1) * 100;
        printf("[realloc] 확장 후 buf 요소: ");
        for (i = 0; i < newn; i++) printf("%d ", buf[i]);
        printf("\n");
        print_addr("[realloc] buf (주소 변경 가능)", (void*)buf);
    } else {
        printf("[realloc 실패] 기존 buf 유지\n");
    }

    free(buf);
    buf = NULL;
    if (zero) { free(zero); zero = NULL; }
}

/* 5) 함수 포인터/콜백 */
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static int run_op(int x, int y, int (*op)(int,int)) { return op(x, y); }

static void function_pointer_demo(void) {
    int (*fp)(int,int);
    struct FEntry { const char *name; int (*f)(int,int); };
    struct FEntry table[3];
    int x = 10, y = 3;
    size_t i;

    hr("5) 함수 포인터/콜백");

    /* 테이블 초기화(C90에서는 컴파일타임 리터럴 배열 대신 대입 사용해도 됨) */
    table[0].name = "add"; table[0].f = add;
    table[1].name = "sub"; table[1].f = sub;
    table[2].name = "mul"; table[2].f = mul;

    /* 단일 포인터 */
    fp = add;
    printf("[단일] add(7,5) via fp = %d\n", fp(7,5));

    /* 테이블로 콜백 선택 */
    for (i = 0; i < (sizeof(table)/sizeof(table[0])); i++) {
        printf("[테이블] %s(%d,%d) = %d\n",
               table[i].name, x, y, table[i].f(x,y));
    }

    /* 콜백 전달 */
    printf("[콜백] run_op(add) = %d\n", run_op(x, y, add));
    printf("[콜백] run_op(sub) = %d\n", run_op(x, y, sub));
    printf("[콜백] run_op(mul) = %d\n", run_op(x, y, mul));
}

/* main */
int main(void) {
    direct_indirect_access_demo();
    array_pointer_demo();
    struct_pointer_demo();
    struct_pointer_pp_demo();
    dynamic_memory_demo();
    function_pointer_demo();
    return 0;
}

