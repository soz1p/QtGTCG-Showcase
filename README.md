<!-- portfolio-cover-v1 -->
# QtGTCG — OpenGL Multiview

**Geometry · Camera · Projection · Qt Widgets**

![C++17](https://img.shields.io/badge/C%2B%2B17-25292e?style=flat-square) ![Qt](https://img.shields.io/badge/Qt-25292e?style=flat-square) ![OpenGL 3.3](https://img.shields.io/badge/OpenGL%203.3-25292e?style=flat-square) ![GLSL](https://img.shields.io/badge/GLSL-25292e?style=flat-square) ![CMake](https://img.shields.io/badge/CMake-25292e?style=flat-square)

GTCG 스터디 · 그래픽스 수학 구현

[**Portfolio ↗**](https://soz1p.github.io/jeon-sojin-portfolio/#projects)

Geometric Tools for Computer Graphics 스터디의 기하학·선형대수 개념을 네 시점에서 확인할 수 있는 Qt 기반 뷰어로 구현합니다.

<p align="center"><img src="images/qtgtcg-multiview.png" alt="QtGTCG — OpenGL Multiview — project preview" width="740"></p>
<p align="center"><sub>동일 기하·카메라 구성의 오프스크린 렌더링 · Top / Front / Side / Perspective</sub></p>

## Highlights

| 4 Views | 2 Projections |
| :---: | :---: |
| Top · Front · Side · Perspective | Orthographic · Perspective |

[Study notes](https://app.notion.com/p/CTGC-Study-45d57523f9ec45c79d89409dbbc9b786)

## My Contributions

기하 데이터 구성, 카메라 및 투영 행렬, OpenGL 렌더링, Qt 멀티뷰 GUI.

## Graphics Mathematics

| Concept | Implementation |
| --- | --- |
| Geometry | 점·선분·삼각형·큐브의 정점 및 법선 구성 |
| Camera | 뷰 행렬, 궤도 회전 및 줌 |
| Projection | 축 정렬 직교 투영과 원근 투영 |
| Rendering | VAO/VBO/EBO, GLSL 기반 조명 |
| GUI | Qt Widgets 및 QOpenGLWidget을 이용한 2×2 멀티뷰 |

## Controls

- Perspective 뷰에서 왼쪽 드래그: 카메라 회전
- 마우스 휠: 확대·축소
- R: 포커스한 뷰의 카메라 초기화

## Project Background

『Geometric Tools for Computer Graphics』를 읽는 연구실 스터디를 바탕으로 학습한 개념을 직접 구현한 프로젝트입니다. 기존 연구실 스터디 코드의 출처는 WiseNine/QtGTCG입니다. 이 저장소는 4분할 3D 뷰어를 정리한 포트폴리오 버전입니다.

## Shared Scene

네 QOpenGLWidget은 하나의 `std::shared_ptr<Mesh3D>`를 공유합니다. 기하 데이터는 같고 각 뷰의 카메라와 투영만 다릅니다. Top은 XZ, Front는 XY, Side는 ZY 평면을 직교 투영하고 Perspective는 궤도 카메라로 원근 투영합니다.

## Source Scope

기하·카메라·렌더링·Qt GUI 소스와 셰이더 및 CMake 구성을 제공합니다. 연구실의 의료영상·물리 시뮬레이션 코드는 포함하지 않습니다. 스터디 기반 코드의 출처는 위 Project Background에 명시했습니다.
