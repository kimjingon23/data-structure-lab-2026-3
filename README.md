#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>
#include <QMessageBox>
#include <vector>
#include <QString>

// 1. 그래프 자료구조: 노드(장소) 정의
struct Place {
    int id;
    QString name;
    int cost;
    int x; // 지도 위 버튼 X 좌표
    int y; // 지도 위 버튼 Y 좌표
};

class DateCourseApp : public QMainWindow {
private:
    std::vector<Place> nodes;
    int timeMatrix[7][7]; // 인접 행렬 (간선 가중치)
    std::vector<int> currentPath; // 사용자가 선택한 경로
    
    QLabel* mapLabel;
    QLabel* statusLabel;
    QPushButton* calcButton;

public:
    DateCourseApp() {
        setWindowTitle("전북대 구정문 데이트 코스 메이커");
        resize(800, 600); // 창 크기 설정
        
        initGraphData();
        initUI();
    }

private:
    // 2. 그래프 데이터 초기화 (Hardcoding)
    void initGraphData() {
        // 노드(장소) 정보 입력 
        nodes = {
            {0, "덕진공원", 0, 100, 200},
            {1, "카페 라도", 20000, 250, 300},
            {2, "코츠모", 50000, 650, 400},
            {3, "모노멘션", 5000, 550, 350},
            {4, "오일내", 50000, 650, 400},
            {5, "세븐스타노래방", 4000, 500, 400},
            {6, "뉴뉴키친", 28000, 630, 250}
        };

        // 간선 정보 입력: 인접 행렬 (이동 시간 분 단위)
        int initialMatrix[7][7] = {
            { 0, 15, 12, 10,  12, 10, 11 },
            { 15,  0,  10,  3,  6,  5,  4 },
            { 12,  10,  0,  8,  5,  6,  7 },
            { 10,  3,  8,  0,  5,  3,  5 },
            {  12,  6,  5,  5,  0,  1,  6 },
            { 10,  5,  6,  3,  1,  0,  7 },
            { 11,  4,  7,  5,  6,  7,  0 }
        };
        
        for(int i = 0; i < 7; i++) {
            for(int j = 0; j < 7; j++) {
                timeMatrix[i][j] = initialMatrix[i][j];
            }
        }
    }

    // 3. UI 구성
    void initUI() {
        // 배경 지도 세팅
        mapLabel = new QLabel(this);
        mapLabel->setGeometry(0, 0, 800, 500);
        QPixmap map("map3.png"); // 프로젝트 폴더에 map.png 파일 필요
        if (!map.isNull()) {
            mapLabel->setPixmap(map.scaled(800, 500, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            mapLabel->setText("배경 지도 이미지를 불러올 수 없습니다 (map.png)");
            mapLabel->setAlignment(Qt::AlignCenter);
            mapLabel->setStyleSheet("background-color: lightgray;");
        }

        // 장소 버튼 생성 및 배치
        for (const auto& place : nodes) {
            QPushButton* btn = new QPushButton(place.name, this);
            btn->setGeometry(place.x, place.y, 90, 30);
            
            // 람다식을 이용한 버튼 클릭 이벤트 연결
            connect(btn, &QPushButton::clicked, this, [this, place]() {
                addLocationToPath(place.id);
            });
        }

        // 하단 상태창
        statusLabel = new QLabel("현재 코스: (선택된 장소가 없습니다)", this);
        statusLabel->setGeometry(20, 520, 600, 30);
        statusLabel->setStyleSheet("font-size: 14px; font-weight: bold;");

        // 결과 계산 버튼
        calcButton = new QPushButton("코스 확정 및 예상 비용", this);
        calcButton->setGeometry(650, 520, 130, 40);
        connect(calcButton, &QPushButton::clicked, this, &DateCourseApp::calculateResult);
    }

    // 노드를 경로에 추가하는 함수
    void addLocationToPath(int id) {
        currentPath.push_back(id);
        
        QString pathStr = "현재 코스: ";
        for (size_t i = 0; i < currentPath.size(); i++) {
            pathStr += nodes[currentPath[i]].name;
            if (i < currentPath.size() - 1) {
                pathStr += " -> ";
            }
        }
        statusLabel->setText(pathStr);
    }

    // 최종 그래프 데이터 계산 (비용 및 시간)
    void calculateResult() {
        if (currentPath.empty()) {
            QMessageBox::warning(this, "경고", "코스를 먼저 선택해주세요!");
            return;
        }

        int totalCost = 0;
        int totalTime = 0;

        // 선택된 노드의 총 비용 계산
        for (int id : currentPath) {
            totalCost += nodes[id].cost;
        }

        // 선택된 경로 간의 간선 가중치(시간) 합산
        for (size_t i = 0; i < currentPath.size() - 1; i++) {
            int from = currentPath[i];
            int to = currentPath[i+1];
            totalTime += timeMatrix[from][to];
        }

        // 결과 출력 포맷
        QString resultMsg = QString("총 예상 비용: %1원\n총 이동 시간: %2분\n\n즐거운 데이트 되세요!")
                                .arg(totalCost)
                                .arg(totalTime);

        // 메시지 박스 출력
        QMessageBox::information(this, "데이트 코스 요약", resultMsg);
        
        // 계산 후 초기화 (원할 경우 주석 해제)
        // currentPath.clear();
        // statusLabel->setText("현재 코스: (선택된 장소가 없습니다)");
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    DateCourseApp window;
    window.show();
    return app.exec();
}