#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Record {
  char name[20];
  char gender;   // 'F' or 'M'
  int year;      // 입학년도
  int room;      // 호실
  int penalty;   // 벌점
};

// 파일 읽기
int loadMembers(struct Record* p[], int max){
  FILE* fp = fopen("members.txt", "rt");
  int n = 0;
  if(fp == NULL) return 0;
  while(n < max){
    struct Record* r = (struct Record*)malloc(sizeof(struct Record));
    if(fscanf(fp, "%19s %c %d %d %d", r->name, &r->gender,
              &r->year, &r->room, &r->penalty) != 5){
      free(r);
      break;
    }
    p[n++] = r;
  }
  fclose(fp);
  return n;
}

// 15-0. 목록
void listMembers(struct Record* p[], int n){
  int i;
  printf("이름 성별 학번 호실 벌점\n");
  for(i = 0; i < n; i++){
    printf("%s [%c] %d %d %d\n", p[i]->name, p[i]->gender,
           p[i]->year, p[i]->room, p[i]->penalty);
  }
}

// 이름으로 찾기 (정확히 일치)
struct Record* findByName(struct Record* p[], int n, const char* name){
  int i;
  for(i = 0; i < n; i++){
    if(strcmp(p[i]->name, name) == 0) return p[i];
  }
  return NULL;
}

// 호실 검사: 0=가능, 1=호실 오류, 2=층 오류, 3=인원초과
int checkRoom(struct Record* p[], int n, struct Record* target, int newRoom){
  int i, cnt = 0;
  int floor = newRoom / 100;
  int num = newRoom % 100;

  if(newRoom == target->room) return 0;                              // 이전 호실 그대로
  if((floor != 1 && floor != 2) || num < 1 || num > 15) return 1;    // 호실 오류
  if(target->gender == 'F' && floor != 1) return 2;                  // 층 오류
  if(target->gender == 'M' && floor != 2) return 2;
  for(i = 0; i < n; i++){
    if(p[i] != target && p[i]->room == newRoom) cnt++;
  }
  if(cnt >= 2) return 3;                                             // 인원초과
  return 0;
}

// 15-1. 호실변경
void changeRoom(struct Record* p[], int n){
  char name[20];
  struct Record* target;
  int newRoom, result;

  printf("호실 변경하려는 학생 이름은? >> ");
  scanf("%19s", name);
  target = findByName(p, n, name);
  if(target == NULL){
    printf("해당 학생이 없습니다.\n");
    return;
  }
  printf("이름 성별 학번 호실 벌점\n");
  printf("%s [%c] %d %d %d\n", target->name, target->gender,
         target->year, target->room, target->penalty);

  while(1){
    printf("새로운 호실을 입력하시오. >> ");
    if(scanf("%d", &newRoom) != 1){
      while(getchar() != '\n');
      printf("배정불가(호실 오류)\n");
      continue;
    }
    result = checkRoom(p, n, target, newRoom);
    if(result == 0){
      target->room = newRoom;
      printf("수정완료!\n");
      break;
    }
    else if(result == 1) printf("배정불가(호실 오류)\n");
    else if(result == 2) printf("배정불가(층 오류)\n");
    else printf("배정불가(인원초과)\n");
  }
}

// 15-2. 벌점부여
void addPenalty(struct Record* p[], int n){
  char name[20];
  struct Record* target;

  printf("벌점을 부여할 학생 이름은? >> ");
  scanf("%19s", name);
  target = findByName(p, n, name);
  if(target == NULL){
    printf("해당 학생이 없습니다.\n");
    return;
  }
  if(target->penalty >= 10){
    printf("이미 최대 벌점(10점)입니다.\n");
    return;
  }
  target->penalty++;
  printf("%s 학생에게 벌점 1점을 부여했습니다. (현재 벌점: %d)\n",
         target->name, target->penalty);
}

// 15-3. 검색
void findMembers(struct Record* p[], int n){
  int i, found = 0;
  char name[20];
  while(1){
    printf("검색하려는 학생 이름을 2글자 이상 입력하세요. >> ");
    scanf("%s", name);
    if(strlen(name) > 1) break;
  }
  for(i = 0; i < n; i++){
    if(strstr(p[i]->name, name) != NULL){
      if(found == 0) printf("이름 성별 학번 호실 벌점\n");
      printf("%s [%c] %d %d %d\n", p[i]->name, p[i]->gender,
             p[i]->year, p[i]->room, p[i]->penalty);
      found++;
    }
  }
  if(found == 0) printf("검색 결과가 없습니다.\n");
}

// 15-4. 보고서 저장
void saveReport(struct Record* p[], int n){
  FILE* file1;
  int i, k, y, floor, num, cnt;
  int male = 0, female = 0;
  const char* label[3] = {"공실", "1인실", "2인실"};

  file1 = fopen("report.txt", "wt");
  if(file1 == NULL){
    printf("report.txt를 만들 수 없습니다.\n");
    return;
  }

  fprintf(file1, "다윗관 현황 보고서\n");

  // 1. 전체 관생수, 남녀 학생 수
  for(i = 0; i < n; i++){
    if(p[i]->gender == 'M') male++;
    else female++;
  }
  fprintf(file1, "1. 거주학생 수 : %d명 (남 %d명, 여 %d명)\n\n", n, male, female);

  // 2. 호실 현황
  fprintf(file1, "2. 호실 현황\n");
  for(k = 0; k < 3; k++){
    fprintf(file1, "%d) %s :", k + 1, label[k]);
    for(floor = 1; floor <= 2; floor++){
      for(num = 1; num <= 15; num++){
        cnt = 0;
        for(i = 0; i < n; i++){
          if(p[i]->room == floor * 100 + num) cnt++;
        }
        if(cnt == k) fprintf(file1, " %d", floor * 100 + num);
      }
    }
    fprintf(file1, "\n");
  }
  fprintf(file1, "\n");

  // 3. 학번별 현황
  fprintf(file1, "3. 학번별 현황\n");
  for(y = 2015; y <= 2018; y++){
    cnt = 0;
    for(i = 0; i < n; i++){
      if(p[i]->year == y) cnt++;
    }
    fprintf(file1, "%d) %d학번 : %d명\n", y - 2014, y, cnt);
  }
  fprintf(file1, "\n");

  // 4. 고벌점자 (벌점 7점 이상)
  cnt = 0;
  for(i = 0; i < n; i++){
    if(p[i]->penalty >= 7) cnt++;
  }
  fprintf(file1, "4. 고벌점자 : %d명\n", cnt);
  for(i = 0; i < n; i++){
    if(p[i]->penalty >= 7) fprintf(file1, "%s ", p[i]->name);
  }
  fprintf(file1, "\n\n");

  // 5. 관생 목록
  fprintf(file1, "5. 관생 목록\n");
  fprintf(file1, "이름 성별 학번 호실 벌점\n");
  for(i = 0; i < n; i++){
    fprintf(file1, "%s [%c] %d %d %d\n", p[i]->name, p[i]->gender,
            p[i]->year, p[i]->room, p[i]->penalty);
  }

  fclose(file1);
  printf("report.txt에 저장했습니다.\n");
}

int main(){
  struct Record* p[100];
  int n, menu, i;

  n = loadMembers(p, 100);
  if(n == 0){
    printf("members.txt를 읽지 못했습니다.\n");
    return 1;
  }
  printf("%d명이 저장된 파일을 읽었습니다.\n", n);

  while(1){
    printf("\n[1]목록 [2]호실변경 [3]벌점부여 [4]검색 [5]보고서 저장 [0]종료 >> ");
    if(scanf("%d", &menu) != 1) break;
    if(menu == 0) break;
    else if(menu == 1) listMembers(p, n);
    else if(menu == 2) changeRoom(p, n);
    else if(menu == 3) addPenalty(p, n);
    else if(menu == 4) findMembers(p, n);
    else if(menu == 5) saveReport(p, n);
    else printf("잘못된 메뉴입니다.\n");
  }

  for(i = 0; i < n; i++) free(p[i]);
  return 0;
}
