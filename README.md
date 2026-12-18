# AK8JetStudy_v4

CMS Phase-2 HLT AK8 jet 트리거 성능 스터디 코드. AK8 jet의 종류별(PF/PUPPI/CHS/SoftDrop 등) 키네매틱스, GenJet 매칭, top/W/Z' truth 매칭, gen particle 인벤토리까지 다룬다.

---

## 1. 개요

이 코드는 크게 두 단계로 나뉜다.

1. **분석(Analyze) 단계** — ntuple을 읽어서 컷을 적용하고, 히스토그램을 채운 뒤 ROOT 파일로 저장한다. 이벤트 루프를 도는 유일한 단계이고, 느리다.
2. **플랏(Plot) 단계** — 위에서 저장한 ROOT 파일을 읽어서 PDF를 그린다. ntuple이나 이벤트 루프에 전혀 의존하지 않기 때문에, 이미 만들어둔 ROOT 파일만 있으면 몇 번이든 다시 그릴 수 있다.

이렇게 나눠둔 이유는, 이벤트 루프(분석)는 느리지만 플랏 스타일(색, 범례 위치, 축 범위 등)을 바꾸는 건 자주 하게 되는 작업이라, 그때마다 ntuple을 다시 읽지 않아도 되게 하기 위해서다.

샘플은 세 종류를 다룬다: `ZtoTT`(원래 Z→ττ로 추정했으나, 실제로는 Z'→ττ에 가까운 것으로 확인됨 — 아래 12절 참고), `QCD`, `TTbar`.

---

## 2. 빠른 시작

```bash
# 빌드
make

# 샘플 3종 x pT 컷 6종 전체를 분석+플랏
./run_all.sh

# 분석만 (ROOT 파일만 생성, PDF 없음)
./run_all.sh analyze

# 플랏만 (이미 있는 ROOT 파일에서 PDF만 다시 그림)
./run_all.sh plot

# 샘플 간 비교 플랏 (QCD vs TTbar)
root -l sampleOverlayPlotter.C

# 한 샘플 안에서 pT 컷끼리 비교하는 플랏
root -l overlayPlotter.C
```

---

## 3. 디렉토리/파일 구조

```
AK8JetStudy_v4/
├── JMETree.h / JMETree.cpp        ROOT MakeClass 산출물 (직접 수정 금지 — ntuple 브랜치 바뀌면 재생성)
├── main_analyze.cpp               AK8Analyze 실행 파일의 진입점
├── main_plot.cpp                  AK8Plot 실행 파일의 진입점
├── Makefile
├── run_all.sh                     샘플 x pT 컷 전체를 분석+플랏하는 셸 스크립트
├── overlayPlotter.C               한 샘플 안에서 pT 컷끼리 비교하는 독립 매크로
├── sampleOverlayPlotter.C         샘플끼리(QCD/TTbar) 비교하는 독립 매크로
│
├── config/                        pT 컷별 설정 파일
│   ├── cut_config_pt15.txt
│   ├── cut_config_pt100.txt
│   ├── cut_config_pt150.txt
│   ├── cut_config_pt200.txt
│   ├── cut_config_pt300.txt
│   └── cut_config_pt400.txt
│
├── input/                         샘플별 ROOT 파일 목록 (.list)
│
├── output/                        분석 결과 (ROOT 파일 + PDF), run_all.sh가 채움
│   └── <샘플>/pt<X>/
│       ├── <샘플>_pt<X>.root
│       └── plots/                 카테고리별 서브폴더 (9절 참고)
│
└── src/
    ├── Utils.h                    deltaR(), safeStr() — 공용 헬퍼
    ├── HistoDefs.h                HistoDef 구조체, defaultKinDefs()
    ├── CutConfig.h/.cpp           cut_config_pt*.txt 파싱
    ├── EventSelector.h/.cpp       CutConfig로부터 만들어지는 컷 적용 로직
    ├── JetCollection.h/.cpp       잡 컬렉션 하나에 대한 1D 히스토그램 묶음
    ├── MatchedJetHistos.h/.cpp    HLT 잡 하나가 어떤 reference(Gen jet/top/W/Z')와
    │                              매칭됐을 때의 1D+2D 히스토그램 묶음
    ├── AK8Analyzer.h/.cpp         이벤트 루프 + 히스토그램 채우기 + ROOT 저장
    └── AK8Plotter.h/.cpp          ROOT 읽기 + PDF 그리기 (이벤트 루프 없음)
```

---

## 4. 빌드

```bash
make        # AK8Analyze, AK8Plot 두 실행 파일 빌드
make clean  # .o 파일 및 실행 파일 삭제
```

ROOT 6 필요 (`root-config`가 PATH에 있어야 함).

---

## 5. 실행 방법

### 5.1 AK8Analyze (분석)

```bash
./AK8Analyze \
    --filelist  input/ZtoTTSample_v3.list \
    --output    output/ZtoTT/pt15/ZtoTT_pt15.root \
    --selection config/cut_config_pt15.txt
```

| 옵션 | 기본값 | 설명 |
|---|---|---|
| `--filelist <path>` | 필수 | ROOT 파일 목록 텍스트 (한 줄에 하나, `#`은 주석) |
| `--output <path>` | `./AK8Jets_out.root` | 출력 ROOT 파일 경로. 디렉토리는 자동 생성 |
| `--selection <path>` | 내장 기본값 | 컷 설정 파일 |
| `--treepath <str>` | `JMETriggerNTuple/Events` | ntuple 안의 TTree 경로 |
| `--help` | | 사용법 출력 |

### 5.2 AK8Plot (플랏)

```bash
./AK8Plot --input output/ZtoTT/pt15/ZtoTT_pt15.root
```

| 옵션 | 기본값 | 설명 |
|---|---|---|
| `--input <path>` | 필수 | AK8Analyze가 만든 ROOT 파일 |
| `--output <dir>` | `<input 파일 위치>/plots` | PDF를 저장할 디렉토리 |
| `--help` | | 사용법 출력 |

### 5.3 run_all.sh

`SAMPLES`(ZtoTT/QCD/TTbar)와 `PT_CUTS`(15/100/150/200/300/400) 배열을 이중 루프 돌면서 AK8Analyze → AK8Plot을 순서대로 실행한다. 새 샘플이나 pT 컷을 추가하려면 스크립트 상단의 배열에 추가하고, `config/cut_config_pt<X>.txt`를 만들어두면 된다.

---

## 6. 컷 설정 (`config/cut_config_pt*.txt`)

```
dR       : 0.2    # HLT AK8 <-> Gen AK8 잡 매칭 콘 크기
hltjet pt: 15     # HLT 잡 pT 하한 [GeV] — 파일마다 다름 (15/100/150/200/300/400)
genjet pt: 15     # Gen 잡 pT 하한 [GeV] — 전 파일 공통 15 GeV 고정
topw dr  : 0.8    # AK8 잡 <-> gen top/W/Z' 매칭 콘 크기
```

**`dR`(0.2)와 `topw dr`(0.8)를 다르게 쓰는 이유**: `dR`은 HLT AK8 잡과 Gen AK8 잡처럼 크기가 비슷한 두 잡을 매칭할 때 쓰고, `topw dr`은 AK8 잡 하나를 top/W/Z'라는 점입자(parton)에 매칭할 때 쓴다. AK8 잡의 콘 반지름 자체가 0.8이라, 점입자가 그 안에 들어오는지를 보려면 0.8을 컷으로 써야 한다. 최근에 `topw dr`을 0.2로 쓰는 버전(`top02`/`w02`)도 추가해서 두 워킹포인트를 비교할 수 있게 했다 (7.4절 참고).

새 컷을 추가하려면: (1) `cut_config_pt*.txt`에 키 추가 → (2) `src/CutConfig.h/.cpp`에 파싱 로직 추가 → (3) `src/EventSelector.h/.cpp`에 멤버/게터 추가 → (4) `passHLTJet()`/`passGenJet()`/`passEvent()`에 실제 적용 로직 구현.

---

## 7. 코드 구조 상세

### 7.1 JMETree

`root -l -b -q 'MakeClass.C(...)'`로 생성된 클래스. ntuple의 모든 브랜치(`hltAK8PFJets_pt` 같은 것들, 그리고 `genParticles_*` 계열)를 멤버 포인터로 가지고 있다. **직접 수정하지 말 것** — ntuple에 브랜치가 추가/변경되면 이 파일을 통째로 재생성해야 한다.

### 7.2 CutConfig / EventSelector

- `CutConfig`: 텍스트 파일을 파싱해서 `dRcut`/`hltJetPtMin`/`genJetPtMin`/`topWDRcut` 네 값을 갖는다.
- `EventSelector`: `CutConfig`로 초기화되고, 실제 컷 적용 함수 세 개를 제공한다 — `passEvent()`(이벤트 레벨, 현재는 항상 true), `passHLTJet()`(HLT 잡 pT 컷), `passGenJet()`(Gen 잡 pT 컷).

### 7.3 JetCollection

잡 컬렉션 하나(예: PF, PUPPI, Gen AK8, 또는 Gen Top/W/Z' truth)에 대한 히스토그램 묶음을 관리하는 범용 컨테이너. 세 가지 채우기 방식이 있다.

- `fillWithCut()`: 컷을 통과하는 모든 잡을 채움 (inclusive)
- `fillRankedWithCut()`: 이벤트당 pT 랭크 N번째(0=leading, 1=subleading) 잡 하나만 채움
- `fillMultiplicityWithCut()`: 컷을 통과하는 잡 개수를 세서 `njet`에 채움

Gen top/W/Z' truth 히스토그램(`genTopCol_`/`genWCol_`/`genZpCol_`)도 이 클래스를 재사용하는데, 이 경우는 컷 기반 메소드 대신 `fill(key, value)`를 직접 호출한다 (진짜 잡이 아니라 gen particle이라 pT 컷 개념이 딱 안 맞아서).

### 7.4 MatchedJetHistos

HLT 잡 하나가 어떤 reference(Gen AK8 잡 / gen top / gen W / gen Z')와 매칭됐을 때 채워지는 1D+2D 히스토그램 묶음. `matchTag`라는 문자열로 여러 종류의 매칭을 구분한다 — 같은 클래스를 여러 용도로 재사용한다.

| matchTag | ROOT 최상위 디렉토리 | reference | ΔR 컷 |
|---|---|---|---|
| `""` (없음) | `genMatching` | Gen AK8 jet | `dRcut` (0.2) |
| `"lead"` | `leadMatching` | Gen AK8 jet, 이벤트의 leading HLT 잡만 | `dRcut` (0.2) |
| `"sublead"` | `subleadMatching` | Gen AK8 jet, 이벤트의 subleading HLT 잡만 | `dRcut` (0.2) |
| `"top"` | `topMatching` | Gen top/tbar | `topWDRcut` (0.8) |
| `"w"` | `wMatching` | Gen W+/W- | `topWDRcut` (0.8) |
| `"top02"` | `topMatching02` | Gen top/tbar | `dRcut` (0.2) — top 매칭을 더 타이트한 콘으로 |
| `"w02"` | `wMatching02` | Gen W+/W- | `dRcut` (0.2) |
| `"zp"` | `zpMatching` | Gen Z' (탐색적, 아래 12절 참고) | `topWDRcut` (0.8) |

각 인스턴스가 갖는 히스토그램 (`book()` 기준):

- 1D: `dR_all`(컷 전 ΔR), `dR`(컷 후 ΔR), `hlt_pt`, `hlt_mass`, `gen_pt`, `gen_mass`, `n_matched`(이벤트당 매칭된 잡 개수)
- top/W/Z' 매칭에만 의미 있는 크로스체크: `dR_genAK8_all`, `dR_genAK8`(같은 잡이 Gen AK8 잡과도 매칭되는지), `hlt_pt_genAK8matched`, `hlt_mass_genAK8matched`(그 크로스체크를 통과한 잡만의 pt/mass)
- 2D: `hlt_mass_vs_hlt_pt`, `hlt_mass_vs_gen_pt`, `pt_response_vs_gen_pt`, `mass_response_vs_gen_pt`

### 7.5 AK8Analyzer

`JMETree`를 상속받는 유일한 클래스. `run()` 하나로 아래를 전부 수행한다.

1. `bookKinematics()` / `bookRankedKinematics()` / `bookMultiplicity()` — inclusive/leading/subleading 키네매틱스 + njet 히스토그램 생성
2. `bookMatching()` / `bookRankedMatching()` — Gen AK8 잡 매칭 (inclusive + leading/subleading)
3. `bookTopWMatching()` / `bookTopWMatching02()` — top/W 매칭 (0.8, 0.2 두 워킹포인트)
4. `bookZpMatching()` — Z' 매칭
5. `bookHiggsMatching()` — Gen Higgs(pdgId=25) 매칭 (ΔR<0.8, XtoHH_MX500to1000용으로 추가)
6. `bookGenInventory()` — t/tbar/W+/W-/Z'/H 카운팅 히스토그램 (last-copy 버전 + status 무관 버전)
7. `bookGenTruthKinematics()` — gen top/W/Z'/Higgs 자체의 pt/y/phi/E/mass
8. `eventLoop()` — 위에서 만든 모든 히스토그램을 실제로 채움 (Higgs 매칭도 `doPartonMatching()`으로, `higgsParentFinder_.fillEvent()` 별도 호출)
9. `saveROOT()` — ROOT 파일로 저장 (8절의 디렉토리 구조로)

top/W/Z'/Higgs 매칭 로직은 `doPartonMatching()`이라는 람다 하나로 통합돼 있어서(0.8/0.2 버전, top/W/Z'/Higgs 네 대상 전부) 중복 코드가 없다.

**final-copy 판정**: gen particle이 top/tbar/W+/W-/Z'인지 확인할 때 `status` 코드가 아니라 `statusFlags`의 `isLastCopy` 비트(bit 13)를 쓴다. `status` 코드는 입자 종류마다 다르지만(TTbar 이벤트에서 top은 62, W는 52 확인됨), `isLastCopy`는 "이 생성자 히스토리에서 이 입자의 마지막 카피"라는 의미로 종류에 상관없이 일관되다.

### 7.6 AK8Plotter

`AK8Analyzer`가 저장한 ROOT 파일을 읽어서 PDF를 그리기만 하는 클래스. 이벤트 루프도, `JMETree`도 필요 없다. `AK8Analyzer`의 `bookXXX()`/`defineXXX()` 함수들과 1:1로 대응하는 함수들이 있고, 반드시 서로 리스트(컬렉션 이름/색/순서)가 일치해야 한다 — 하나가 바뀌면 반대편도 같이 바꿔야 함.

### 7.7 GenDecayFinder

특정 부모 입자(예: Z')의 final-copy가 **실제로 무엇으로 붕괴하는지** 확인하는 독립 클래스 (`src/GenDecayFinder.h/.cpp`). "ZtoTT" 샘플의 Z'가 정말 ττ로 붕괴하는지 불확실했던 걸 Python(`uproot`)으로 직접 조사해서 확정한(8850/8850 이벤트 전부 τ⁺τ⁻, 다른 채널 없음) 결과를, 매번 손으로 다시 확인할 필요 없이 코드에 상시 포함시킨 것.

- `fillEvent()`: `genParticles_*` 브랜치를 직접 받아서 `isLastCopy`인 부모(|pdgId|==parentAbsPdgId)를 찾고, 그 `daughterIndices`를 따라가 자식 입자 pdgId를 전부 카운트. TLorentzVector 변환까지 클래스 내부에서 처리 — 호출하는 쪽(`AK8Analyzer`)은 브랜치만 넘기면 됨.
- 결과물 두 가지: (1) 카테고리별 daughter 개수 바 차트 (`genDecayInventory_Zprime`, 설정 안 된 채널은 "Other" bin으로 잡힘 — 카테고리 목록이 실제로 전부 커버하는지 확인용), (2) 지정한 daughter 종(현재 tau, |pdgId|==15) 하나의 pt/y/phi/E/mass 키네매틱스 (`JetCollection` 재사용, `genTruth/genTau/`에 저장)
- 현재 인스턴스 3개 (`AK8Analyzer`/`AK8Plotter` 양쪽에 동일한 설정으로 존재, 다른 부모/자식 조합에도 재사용 가능하도록 일반화해서 설계함):
  - `zpDecayFinder_` — 부모 Z'(pdgId 32), daughter Gen Tau(|pdgId| 15).
  - `higgsDecayFinder_` — 부모 Higgs(pdgId 25). 2026-09-18에 raw ntuple(XtoHH_MX500to1000, 60개 파일/18,063 이벤트/Higgs 36,126개)을 Python(`uproot`)으로 직접 스캔해서 카테고리 목록을 정함: 결과가 실제 SM branching ratio(bb̄ 58% 등)가 아니라 τ⁺τ⁻/gg/e⁺e⁻/cc̄/bb̄/μ⁺μ⁻ 각 ~14%, dd̄/uū/ss̄ 각 ~5%인 **거의 균등 분포**였고 WW/ZZ/γγ 채널은 한 건도 없었음 — 이 벤치마크 샘플은 실제 힉스 물리가 아니라 트리거를 다양한 채널에서 테스트하려고 설계된 것으로 보임. Daughter kinematics는 b쿼크(|pdgId| 5)로 추적 (`genTruth/genBfromHiggs/`).
  - `topDecayFinder_` — 부모 top(pdgId 6), daughter 카테고리 W±/b/b̄ 뿐 (SM에서 t→Wb가 거의 100%이므로 "Other" bin은 항상 0에 가까워야 함 — TTbar 샘플에서 검증용). Daughter kinematics는 W 보손(|pdgId| 24)으로 추적 (`genTruth/genWfromTop/`).

### 7.8 GenParentFinder

`GenDecayFinder`와 반대 방향 질문에 답하는 독립 클래스 (`src/GenParentFinder.h/.cpp`): "이미 알고 있는 daughter(예: Higgs, pdgId=25)가 실제로 무엇으로부터 생성됐는가?" XtoHH_MX500to1000 샘플의 "X" 공명 입자는 모델에 따라 pdgId가 39(radion), 35(H0), 5000039(bulk graviton) 등 제각각이라 Z'=32처럼 미리 하드코딩할 수 없어서, 이 클래스는 pdgId를 **추측하지 않고 직접 알아낸다**.

- `fillEvent()`: `isFirstCopy`(statusFlags bit 12)인 daughter(|pdgId|==daughterAbsPdgId)를 찾아서, `motherIndices`를 따라 올라가며 같은 종(자기 자신의 카피)은 건너뛰고 처음 만나는 다른 pdgId를 "진짜 부모"로 집계. 이벤트마다 반복하며 `std::map<int,Long64_t>`로 부모 pdgId별 카운트를 누적.
- `writeHistos()`: 이벤트 루프가 다 끝난 뒤에야 어떤 pdgId들이 나왔는지 알 수 있으므로, 이 시점에 카운트 내림차순으로 정렬해서 TH1F(`genParentInventory_<daughterLabel>`)를 그때 만듦 — `GenDecayFinder`의 인벤토리와 달리 bin이 미리 선언돼 있지 않음. bin label은 몇 가지 흔한 PDG ID(25=H, 35=H0, 39=Radion, 5000039=Bulk G 등)는 이름으로, 나머지는 raw pdgId 숫자로 표시.
- 현재 인스턴스: `higgsParentFinder_` (`AK8Analyzer`/`AK8Plotter` 양쪽 동일 설정) — daughter Gen Higgs(|pdgId| 25). KNU에서 실제 XtoHH ntuple로 한 번 돌려서 `genParentInventory_Higgs`를 보면, 가장 카운트 많은 bin이 곧 "X"의 pdgId다.

---

## 8. ROOT 파일 내부 구조

`<샘플>_pt<X>.root` 하나가 갖는 최상위 디렉토리:

```
kinematics/<prefix>/                 pt, eta, phi, mass, njet   [inclusive, 컷 통과하는 모든 잡]
leadingKinematics/<prefix>/          pt, eta, phi, mass         [이벤트당 leading 잡 1개]
subleadingKinematics/<prefix>/       pt, eta, phi, mass         [이벤트당 subleading 잡 1개]

genMatching/<prefix>_matching/       Gen AK8 잡 매칭 (inclusive)
leadMatching/<prefix>_lead_matching/         Gen AK8 잡 매칭, leading 잡만
subleadMatching/<prefix>_sublead_matching/   Gen AK8 잡 매칭, subleading 잡만

topMatching/<prefix>_top_matching/       Gen top/tbar 매칭 (ΔR<0.8)
wMatching/<prefix>_w_matching/           Gen W+/W- 매칭 (ΔR<0.8)
topMatching02/<prefix>_top02_matching/   Gen top/tbar 매칭 (ΔR<0.2)
wMatching02/<prefix>_w02_matching/       Gen W+/W- 매칭 (ΔR<0.2)
zpMatching/<prefix>_zp_matching/         Gen Z' 매칭 (탐색적, ΔR<0.8)
higgsMatching/<prefix>_higgs_matching/   Gen Higgs 매칭 (ΔR<0.8, XtoHH_MX500to1000용)

genTruth/genTop/, genTruth/genW/, genTruth/genZprime/, genTruth/genHiggs/
                                      Gen top/W/Z'/Higgs 자체의 pt/y/phi/E/mass (매칭과 무관)
genTruth/genTau/                     Z'의 daughter tau pt/y/phi/E/mass (GenDecayFinder)
genTruth/genBfromHiggs/              Higgs의 daughter b쿼크 pt/y/phi/E/mass (GenDecayFinder)
genTruth/genWfromTop/                top의 daughter W보손 pt/y/phi/E/mass (GenDecayFinder)

genParticleInventory                 [TH1F, 최상위] t/tbar/W+/W-/Z'/H 카운트 (last-copy만)
genParticleInventoryAllStatus        [TH1F, 최상위] 같은 카운트, status 무관 (모든 카피)
genDecayInventory_Zprime             [TH1F, 최상위] Z' daughter pdgId 카운트 (τ⁻/τ⁺/Other)
genDecayInventory_Higgs              [TH1F, 최상위] Higgs daughter pdgId 카운트 (b/b̄/c/c̄/s/s̄/u/ū/d/d̄/
                                      τ⁻/τ⁺/μ⁻/μ⁺/e⁻/e⁺/g/Other)
genDecayInventory_Top                [TH1F, 최상위] top daughter pdgId 카운트 (W+/W-/b/b̄/Other)
genParentInventory_Higgs             [TH1F, 최상위] Higgs의 실제 production parent pdgId 카운트
                                      (GenParentFinder — XtoHH의 "X"가 무엇인지 여기서 확인)

hltJetPtMin, genJetPtMin, dRcut, topWDRcut, nEventsPassed
                                      [TParameter<double>, 최상위] 이 run의 메타데이터
```

`<prefix>`는 `hltAK8PFJets`, `hltAK8PFPuppiJets`, `hltAK8PFPuppiJetsCorrected`, `hltAK8PFCHSJets`, `hltAK8PFCHSJetsCorrected`, `hltAK8PFPuppiSoftDropJets`, `hltAK8PFPuppiSoftDropSubJets` 7개 (+ `kinematics`/`leadingKinematics`/`subleadingKinematics`에는 `ak8GenJetsNoNu`도 포함).

---

## 9. AK8Plot이 만드는 PDF (카테고리별)

`AK8Plot --input <root> [--output <dir>]`을 실행하면 `<dir>` 아래 아래 구조로 PDF가 나온다 (기본 `<dir>`은 입력 ROOT 파일 위치의 `plots/`).

```
kinematics/
├── overlay/            7개 컬렉션(+Gen AK8) 오버레이, 변수별 1장씩
├── singles/             컬렉션별 개별 플랏 (스탯박스 포함)
├── leading_subleading/  leading/subleading 잡만의 오버레이
└── multiplicity/        njet 오버레이

genParticles/
├── inventory/           AK8_genParticleInventory.pdf (last-copy 카운트)
│                        AK8_genParticleInventoryAllStatus.pdf (status 무관 카운트)
│                        AK8_genDecayInventory_Zprime.pdf (Z' daughter 카운트: τ⁻/τ⁺/Other)
│                        AK8_genDecayInventory_Higgs.pdf (Higgs daughter 카운트: b/c/s/u/d/τ/μ/e/g/Other)
│                        AK8_genDecayInventory_Top.pdf (top daughter 카운트: W+/W-/b/b̄/Other)
│                        AK8_genParentInventory_Higgs.pdf (Higgs의 production parent 카운트 — XtoHH의 "X" 정체 확인용)
└── truth/genTop|genW|genZprime|genHiggs|genTau|genBfromHiggs|genWfromTop/   각 입자의 pt/y/phi/E/mass 개별 플랏
                                           (genTau = Z'의 daughter tau)

matching/
├── genAK8/               Gen AK8 잡 매칭 (inclusive) — dR, hlt_pt/mass 오버레이+싱글, 2D
├── genAK8_leading/        〃, leading 잡만
├── genAK8_subleading/     〃, subleading 잡만
├── top/                   Gen top 매칭 (ΔR<0.8) — dR, hlt_pt/mass 오버레이+싱글,
│                          genAK8dR(크로스체크), hlt_pt/mass_genAK8matched(서브셋), 2D
├── w/                     Gen W 매칭 (ΔR<0.8), 위와 동일 구성
├── top02/                 Gen top 매칭 (ΔR<0.2), 위와 동일 구성
├── w02/                   Gen W 매칭 (ΔR<0.2), 위와 동일 구성
├── zp/                    Gen Z' 매칭 (ΔR<0.8, 탐색적), 위와 동일 구성
└── higgs/                 Gen Higgs 매칭 (ΔR<0.8, XtoHH_MX500to1000용), top/w와 동일 구성
```

**주요 파일 이름 규칙**

| 패턴 | 의미 |
|---|---|
| `AK8_kin_<var>_overlay.pdf` | 키네매틱스, 전체 컬렉션 오버레이 |
| `AK8_kin_<label>_<var>.pdf` | 키네매틱스, 컬렉션 하나만 |
| `AK8Match_<label>_dR.pdf` | 매칭의 ΔR 분포 (컷 전/후) + 매칭 비율 |
| `AK8Match_<label>_genAK8dR.pdf` | top/W/Z' 매칭된 잡 중 Gen AK8 잡도 매칭됐는지 크로스체크 |
| `AK8Match_<tag>_hlt_pt_overlay.pdf` | 매칭된 잡의 HLT pT, 전체 컬렉션 오버레이 |
| `AK8Match_<tag>_<label>_hlt_pt.pdf` | 위와 같은 내용, 컬렉션 하나만 (스탯박스 포함 싱글 플랏) |
| `AK8Match_<tag>_hlt_pt_genAK8matched_overlay.pdf` | 위 중에서 Gen AK8 잡도 매칭된 서브셋만, 오버레이 |
| `AK8Match_<tag>_<label>_hlt_pt_genAK8matched.pdf` | 위와 같은 내용, 컬렉션 하나만 |
| `AK8Match_<label>_<2D 변수>.pdf` | 2D 상관관계 플랏 |

`hlt_pt`/`hlt_mass`/`gen_pt`/`gen_mass`/`n_matched`/`hlt_pt_genAK8matched`/`hlt_mass_genAK8matched` 전부 오버레이(`draw1DMatchOverlay`)와 싱글(`drawMatchSingle`) 두 버전이 같은 폴더에 함께 저장된다.

`AK8_kin_mass_overlay.pdf`(전체 잡의 inclusive 질량 분포)와 `AK8Match_hlt_mass_overlay.pdf`(Gen 매칭된 잡만의 질량 분포)는 서로 다른 플랏이니 주의 — 후자가 더 정제된(진짜 AK8 jet에서 나온) 분포다.

---

## 10. 독립 매크로 (root -l로 직접 실행)

### 10.1 overlayPlotter.C

**pT 컷끼리** 비교, 샘플별로 각각 (`kSamples` = ZtoTT/QCD/TTbar 각각에 대해 전체 과정을 한 번씩 반복). `output/<샘플>/pt<X>/...root` 파일들을 pT 6종 모두 열어서 `output/overlay/<샘플>/` 아래 카테고리별로 저장한다.

```
output/overlay/
├── ZtoTT/
│   ├── kinematics/         inclusive pt/eta/mass, pT 컷 6종 오버레이
│   ├── multiplicity/       njet, pT 컷 6종 오버레이
│   ├── matching_genjet/    Gen AK8 잡 매칭 (inclusive)
│   ├── matching_lead/      〃, leading 잡만
│   ├── matching_sublead/   〃, subleading 잡만
│   ├── matching_top/       Gen top 매칭 (ΔR<0.8) + genAK8matched 서브셋
│   ├── matching_w/         Gen W 매칭 (ΔR<0.8) + genAK8matched 서브셋
│   ├── matching_top02/     Gen top 매칭 (ΔR<0.2) + genAK8matched 서브셋
│   ├── matching_w02/       Gen W 매칭 (ΔR<0.2) + genAK8matched 서브셋
│   └── matching_zp/        Gen Z' 매칭 (ΔR<0.8) + genAK8matched 서브셋
├── QCD/     (동일 구조)
└── TTbar/   (동일 구조)
```

`sampleOverlayPlotter.C`와 구조/설정(`kMatchTargets`, `hasGenAK8Subset`)이 거의 동일 — 다만 gen truth(top/W/Z' 자체 키네매틱스)는 **의도적으로 뺐다**. gen truth는 HLT pT 컷과 무관하게 채워지는 히스토그램이라, 같은 샘플 안에서 pT 컷끼리 겹쳐 그리면 완전히 똑같은 커브 6개가 겹쳐질 뿐이라 의미가 없다. gen truth를 비교하려면 `sampleOverlayPlotter.C`(샘플끼리 비교, 여기는 내용이 실제로 다름)를 쓴다.

### 10.2 sampleOverlayPlotter.C

**샘플끼리**(QCD/TTbar) 비교. `output/sampleOverlay/pt<X>/` 아래 카테고리별로 저장된다. (2026-08-20: 메인 관심 샘플이 ZtoTT→QCD, 서브가 TTbar로 바뀌면서 `kSamples`에서 ZtoTT는 뺐다 — AK8Analyze/AK8Plot 자체는 여전히 ZtoTT도 처리하므로, 필요하면 `kSamples`에 다시 추가하면 된다.)

```
output/sampleOverlay/
├── pt<X>/
│   ├── kinematics/        (1) inclusive pt/eta/mass, 샘플 2종 오버레이
│   ├── multiplicity/      (2) njet, 샘플 2종 오버레이
│   ├── matching_genjet/   (3) Gen AK8 잡 매칭 (inclusive)
│   ├── matching_lead/     (3) 〃, leading 잡만
│   ├── matching_sublead/  (3) 〃, subleading 잡만
│   ├── matching_top/      (3) Gen top 매칭 (ΔR<0.8) + genAK8matched 서브셋
│   ├── matching_w/        (3) Gen W 매칭 (ΔR<0.8) + genAK8matched 서브셋
│   ├── matching_top02/    (3) Gen top 매칭 (ΔR<0.2) + genAK8matched 서브셋
│   ├── matching_w02/      (3) Gen W 매칭 (ΔR<0.2) + genAK8matched 서브셋
│   └── matching_zp/       (3) Gen Z' 매칭 (ΔR<0.8) + genAK8matched 서브셋
└── genTruth/
    └── genTop|genW|genZprime/   (4) gen truth pt/y/phi/E/mass, 샘플 2종 오버레이
                                  (pT 컷과 무관 — 한 번만 그림, pt15 파일 기준)
```

파일마다 `_abs.pdf`(절대 entries)와 `_norm.pdf`(shape 비교용 면적 정규화) 두 버전이 나온다.

`kMatchTargets`(파일 상단 설정부)에 매칭 대상 종류가 정의돼 있고, `hasGenAK8Subset` 플래그로 어떤 대상이 `hlt_pt_genAK8matched`/`hlt_mass_genAK8matched` 서브셋 플랏을 갖는지 결정한다 (top/w/top02/w02/zp만 가짐 — genjet/lead/sublead는 자기 자신이 이미 Gen AK8 매칭이라 의미 없음).

---

## 11. 물리적 정의 정리

| 개념 | 값/방식 | 이유 |
|---|---|---|
| `dRcut` (기본 0.2) | HLT AK8 ↔ Gen AK8 잡 매칭 | 크기가 비슷한 두 잡끼리 매칭 |
| `topWDRcut` (기본 0.8) | AK8 잡 ↔ gen top/W/Z' 매칭 | AK8 잡 콘 반지름과 동일 — 점입자가 잡 안에 들어오는지 확인 |
| top02/w02 | AK8 잡 ↔ gen top/W 매칭, ΔR<0.2로 타이트하게 | 0.8과 비교용 워킹포인트 |
| `isLastCopy` (statusFlags bit 13) | final-copy 판정 | `status` 코드는 입자 종류마다 다르므로 미사용 |
| Rapidity y (pseudorapidity η 아님) | gen top/W/Z' truth 키네매틱스 | 질량이 있는 입자라 η보다 y가 맞는 정의. `TLorentzVector::SetPtEtaPhiM`은 η만 있어도 pz/E를 정확히 계산하므로 `.Rapidity()` 호출이 안전함 |

---

## 12. 참고 / 알려진 이슈

- **ZtoTT 샘플의 실제 내용**: 이름과 달리 Z→ττ가 아니라 **Z'→ττ로 확정 확인**됨. 처음엔 genParticles에서 pdgId 32가 나온다는 것만으로 "불확실"하게 남겨뒀었는데, `GenDecayFinder`(7.7절)로 daughterIndices를 직접 따라가 확인한 결과 **8850/8850 이벤트 전부 Z'의 daughter가 정확히 {τ⁻(15), τ⁺(-15)}** 이고 다른 붕괴 채널은 단 하나도 없었음 (`genDecayInventory_Zprime` 히스토그램의 "Other" bin이 항상 0이어야 함 — 0이 아니면 이 가정이 깨진 것이니 확인 필요). Z' 매칭(`zpMatching`)은 여전히 **탐색적** 성격 — 보통 boosted top/W와 달리, 하나의 AK8 잡이 Z' 전체(두 개의 τ)를 담지 못할 가능성이 높아서 깨끗한 질량 피크가 안 나올 수 있음.
- **SoftDrop / SoftDrop SubJets 커브가 비어 보이는 문제**: ntuple 버전에 따라 다름 — `uproot`로 직접 확인한 결과 `20260731_v1`은 SoftDrop 잡이 실제로 존재(다만 이벤트당 벡터 길이가 실제 잡 수의 수십 배로 0-패딩돼 있음 — `EventSelector::passHLTJet`이 pt>0 컷을 걸어서 걸러지므로 히스토그램 자체엔 영향 없음), `20260814_v1`은 QCD/TTbar/ZtoTT 세 샘플 전부 SoftDrop 브랜치가 **모든 이벤트에서 완전히 비어있음** (엔튜플 생성 단계 문제로 추정 — 코드 버그 아님). 어떤 ntuple을 쓰는지에 따라 SoftDrop 플랏 유무가 갈리니 확인 필요.
- **XtoHH_MX500to1000 샘플 추가 (2026-09-14)**: X→HH 공명 샘플. Gen Higgs(pdgId=25) 매칭(`higgsMatching`, 7.5/7.6절)과 `GenParentFinder`(7.8절, `higgsParentFinder_`)를 코드에 추가함 — 후자는 X의 정확한 pdgId를 모르는 상태에서(모델에 따라 35/39/5000039 등 제각각) Higgs의 production parent를 직접 역추적해서 알아내는 용도. **아직 실제 XtoHH ntuple로 한 번도 돌려보지 못했음** — KNU 서버에서 `AK8Analyze` 실행 후 `genParentInventory_Higgs` 히스토그램을 확인해서 X의 pdgId를 확정할 것. 또한 `overlayPlotter.C`/`sampleOverlayPlotter.C`의 `kSamples`/`kMatchTargets`에는 아직 XtoHH/higgs 항목을 추가하지 않았음(이번 요청 범위 밖) — 필요하면 top/W/Z' 추가했던 방식 그대로 추가 가능.
- **컴파일 검증**: 이 코드는 로컬 환경(ROOT 미설치)에서 작성돼서, 코드 변경 후 `make`로 실제 컴파일 확인이 필요함.
