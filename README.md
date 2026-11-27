<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/header-dark.svg">
  <img src="images/header-light.svg" alt="QtGTCG: Geometric Tools to Qt/OpenGL multi-view viewer" width="100%">
</picture>

<p align="center">
  <a href="https://soz1p.github.io/jeon-sojin-portfolio/#p-qtgtcg"><b>Portfolio (KO)</b></a> &nbsp;·&nbsp; <a href="https://soz1p.github.io/jeon-sojin-portfolio/?lang=en#p-qtgtcg"><b>Portfolio (EN)</b></a> &nbsp;·&nbsp; <a href="https://fern-stargazer-bb1.notion.site/CTGC-Study-45d57523f9ec45c79d89409dbbc9b786"><b>Study notes (Notion)</b></a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-d97a1c?style=flat-square" alt="C++"> <img src="https://img.shields.io/badge/Qt%20Widgets-d97a1c?style=flat-square" alt="Qt Widgets"> <img src="https://img.shields.io/badge/QOpenGLWidget-d97a1c?style=flat-square" alt="QOpenGLWidget"> <img src="https://img.shields.io/badge/OpenGL%203.3%20Core-d97a1c?style=flat-square" alt="OpenGL 3.3 Core"> <img src="https://img.shields.io/badge/GLSL-d97a1c?style=flat-square" alt="GLSL"> <img src="https://img.shields.io/badge/CMake-d97a1c?style=flat-square" alt="CMake">
</p>

> **핵심 기여** &nbsp; 기하학과 좌표 변환 이론을 Qt/OpenGL 4시점 멀티뷰 뷰어로 직접 구현했습니다.

<p align="center"><img src="images/qtgtcg-multiview.png" alt="Top, Front, Side, Perspective 네 시점 화면" width="760"></p>
<p align="center"><sub>같은 장면을 네 시점에서 동시에 그려, 좌표 변환과 투영이 맞는지 눈으로 검증 · 좌상단부터 Top, Front, Side, Perspective</sub></p>

## At a glance

| 4 Views | 2 Projections | 8 Notes |
| :---: | :---: | :---: |
| Top · Front · Side · Perspective | Orthographic · Perspective | GTCG 스터디 노트 (2024.08–11) |

## STAR

| | |
| :-- | :-- |
| **S** · 상황 | 연구 코드를 활용하는 것만으로는 기하학, 선형대수, 렌더링 원리에 대한 이해가 부족하다고 느꼈습니다. |
| **T** · 과제 | 이론을 읽는 데 그치지 않고, 직접 구현해 결과를 화면으로 검증하는 것이 목표였습니다. |
| **A** · 내가 한 일 | • 『Geometric Tools for Computer Graphics』 7개 장을 4개월간 공부하고 8편의 노트로 정리했습니다.<br>• 외적·법선, 뷰 행렬, 직교·원근 투영을 코드로 구현했습니다.<br>• OpenGL/GLSL로 렌더링하고, Qt로 4개 뷰 위젯과 카메라 조작을 구성했습니다.<br>• 행렬로 그린 결과가 네 시점에서 맞는지 눈으로 확인하며 개념을 검증했습니다. |
| **R** · 결과 | 4시점 멀티뷰 뷰어와 2종의 투영을 구현했고, ‘이해 → 구현 → 시각 검증’으로 공부하는 자기주도 학습 방식을 확립했습니다. |

## Study notes

2024년 8월부터 11월까지 『Geometric Tools for Computer Graphics』(Schneider, Eberly)를 장별로 읽고 개념, 수식, 예시를 [노션](https://fern-stargazer-bb1.notion.site/CTGC-Study-45d57523f9ec45c79d89409dbbc9b786)에 정리했습니다. 🔶 표시한 장은 뷰어에 직접 구현했습니다.

| 날짜 | 장 | 주제 | 다룬 내용 |
| --- | :---: | --- | --- |
| 2024.08.05 | 2 | Matrices and Linear Systems | 튜플과 산술 연산, 벡터 공간·선형 변환·유클리드 거리 등 기본 개념 |
| 2024.08.12 | 3 | Vector Algebra | 생성·선형 독립·기저 변환, 아핀 공간과 프레임, 행렬식과 스칼라 삼중곱, 무게중심 좌표 |
| 2024.08.19 | 4 🔶 | Matrices, Vector Algebra, and Transformations | 내적·외적·텐서곱, 아핀 변환의 행렬 표현, 좌표계 변환, 이동·회전·스케일·반사·전단, 직교·사선·원근 투영, 법선 변환 |
| 2024.08.26 | 5 🔶 | Geometric Primitives in 2D | 직선의 음함수·매개변수 표현, 삼각형, 사각형, 폴리라인과 다각형, 2차·다항 곡선 |
| 2024.09.06 | 6 | Distance in 2D | 점과 직선·선분·폴리라인·다각형 사이의 거리, 볼록 다각형까지의 거리 |
| 2024.09.20 | 7 | Intersection in 2D (2편) | 직선 성분끼리, 직선과 폴리라인·2차·다항 곡선, 2차 곡선끼리의 교차 |
| 2024.11.15 | 9 | Geometric Primitives in 3D | 2차 곡면(quadric surface)과 토러스 |

## From math to code

| 개념 | 구현 |
| --- | --- |
| **기하 기본 요소** | 점·선분·삼각형·큐브를 위치, 색, 법선을 가진 정점 데이터로 표현하고, 장면 경계 상자로 카메라 초기 위치를 잡습니다. |
| **외적과 법선** | `n = normalize((p₁ − p₀) × (p₂ − p₀))` · 정점 순서를 CCW로 통일해 큐브 법선이 바깥을 향하게 하고, 외적 길이가 0인 퇴화 삼각형은 걸러냅니다. |
| **좌표 변환** | `V = lookAt(eye, target, up)` · Perspective 뷰는 장면 중심을 기준으로 궤도 회전합니다. |
| **투영** | `P_ortho = ortho(−h·a, h·a, −h, h, n, f)`, `P_persp = perspective(45°, a, n, f)` · 종횡비 a를 반영해 창 크기가 바뀌어도 도형이 찌그러지지 않습니다. |
| **조명** | GLSL에서 법선과 빛 방향의 내적으로 밝기를 정하는 양면 Lambert 조명으로 면의 방향을 확인합니다. |

## Qt · OpenGL architecture

```
QMainWindow · QtGTCG
└── QGridLayout (2×2)
    ├── QFrame ─ QLabel "Top"          + MeshGLWidget3D : QOpenGLWidget
    ├── QFrame ─ QLabel "Front"        + MeshGLWidget3D
    ├── QFrame ─ QLabel "Side"         + MeshGLWidget3D
    └── QFrame ─ QLabel "Perspective"  + MeshGLWidget3D
QStatusBar · 조작 안내와 셰이더 오류
```

- **Shared scene** · 네 위젯이 하나의 `std::shared_ptr<Mesh3D>`를 공유하고 카메라와 GPU 자원만 뷰마다 둡니다. Top은 XZ, Front는 XY, Side는 ZY 평면을 직교 투영합니다.
- **OpenGL 위젯** · `QOpenGLWidget`을 상속해 컨텍스트 생성, 크기 변경, 그리기를 처리하고 `QOpenGLShaderProgram`, VAO, 버퍼로 GPU 자원을 관리합니다.
- **입력** · 드래그 회전(`QMouseEvent`), 휠 줌(`QWheelEvent`), R 키 카메라 초기화(`QKeyEvent`). 포커스를 가진 뷰만 반응합니다.
- **리소스** · GLSL 파일을 Qt Resource(`QtGTCG.qrc`)에 넣어 실행 위치와 상관없이 불러옵니다.

## Build & run

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<platform>
cmake --build build --config Release
./build/QtGTCG          # Windows: build\Release\QtGTCG.exe
```

Qt 6 또는 Qt 5 (Widgets, Gui, OpenGL), OpenGL 3.3 Core, C++17 컴파일러가 필요합니다.

| 조작 | 동작 |
| --- | --- |
| Perspective 뷰 왼쪽 드래그 | 카메라 궤도 회전 |
| 마우스 휠 | 확대·축소 |
| `R` | 포커스한 뷰의 카메라 초기화 |

## Source map

| 파일 | 역할 |
| --- | --- |
| `point3D` · `linesegment3D` · `triangle3D` · `cube` | 기하 기본 요소와 정점·법선 데이터 |
| `mesh3D` · `renderbatch` | 장면 데이터와 GPU 업로드 단위 |
| `viewcamera` | 뷰 행렬, 직교·원근 투영, 궤도 카메라 |
| `meshglwidget3D` | QOpenGLWidget 렌더링과 입력 처리 |
| `qtgtcg` · `main.cpp` | 2×2 멀티뷰 창 구성 |
| `mesh3D.vs` · `mesh3D.fs` | GLSL 셰이더 (양면 Lambert) |

## Background

연구실 GTCG 스터디에서 공부한 개념을 직접 구현한 프로젝트입니다. 스터디 코드의 출처는 WiseNine/QtGTCG이며, 이 저장소는 4분할 3D 뷰어를 정리한 포트폴리오 버전입니다. 연구실의 의료영상·물리 시뮬레이션 코드는 포함하지 않습니다.

---

<sub>전소진 · Jeon Sojin · Graphics Engineer &nbsp;|&nbsp; <a href="https://soz1p.github.io/jeon-sojin-portfolio/">Portfolio</a> · <a href="https://github.com/soz1p">GitHub</a> · <a href="https://www.linkedin.com/in/soz1p">LinkedIn</a> · jeonsoz1p@gmail.com</sub>
