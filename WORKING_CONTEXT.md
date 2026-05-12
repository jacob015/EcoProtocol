# WORKING_CONTEXT.md

이 문서는 프로젝트 작업 중 발생한 모든 작업 내역, 변경점, 수정 이유, 테스트 결과를 누적 기록하는 작업 로그입니다.

## 작성 규칙

모든 작업 기록은 아래 형식을 따른다.

```md
## 수정사항 #0001
- 진행 시각: YYYY-MM-DD HH:mm:ss KST
- 작업자: AI 또는 사용자
- 작업 목적:
- 작업 대상:
- 작업 전 상태:
- 진행한 작업:
- 수정된 내용:
- 확인한 내용:
- 남은 문제:
- 다음 작업 후보:
```

## 기록 원칙

1. 작업을 진행할 때마다 반드시 새 수정사항 번호를 부여한다.
2. 수정사항 번호는 `#0001`, `#0002`, `#0003` 순서로 증가시킨다.
3. 진행 시각은 반드시 `YYYY-MM-DD HH:mm:ss KST` 형식으로 적는다.
4. 코드 수정, 설정 변경, 에셋 구조 변경, 오류 해결, 테스트 결과를 모두 기록한다.
5. 단순한 대화나 아이디어도 실제 작업 방향에 영향을 주었다면 기록한다.
6. 실패한 시도도 생략하지 않는다.
7. 같은 문제를 반복해서 조사하지 않도록, 원인 후보와 배제한 내용을 함께 적는다.
8. 작업 결과가 완전히 확인되지 않았다면 `확인 필요`라고 명확히 적는다.
9. 추측과 사실을 구분해서 작성한다.
10. 오래된 내용은 삭제하지 않고 계속 누적한다.

## 예시

```md
## 수정사항 #0001
- 진행 시각: 2026-05-07 14:32:10 KST
- 작업자: AI
- 작업 목적: 음성 인식 프로토타입 개발을 위한 프로젝트 규칙 파일 추가
- 작업 대상:
  - WORKING_CONTEXT.md
  - RULES.md
- 작업 전 상태:
  - 프로젝트 내 작업 로그 및 AI 작업 규칙 파일이 없음
- 진행한 작업:
  - 작업 로그 작성 형식 정의
  - AI 작업 전 승인 규칙 정의
- 수정된 내용:
  - WORKING_CONTEXT.md 신규 작성
  - RULES.md 신규 작성
- 확인한 내용:
  - 마크다운 문법 기준으로 읽기 가능한 형식 확인
- 남은 문제:
  - 실제 프로젝트 루트에 파일 추가 필요
- 다음 작업 후보:
  - Unreal 프로젝트 생성 후 초기 폴더 구조 기록
```

## 작업 로그

아래부터 실제 작업 내역을 누적한다.

## 수정사항 #0001
- 진행 시각: 2026-05-07 01:50:12 KST
- 작업자: AI
- 작업 목적: ChiR24 Unreal_mcp MCP 서버 및 McpAutomationBridge 플러그인의 EcoProtocol 적용 가능성 1차 검토
- 작업 대상:
  - C:\Users\jacob\AppData\Local\Temp\EcoProtocol_MCP_Test_20260507_014333\Unreal_mcp
  - C:\mcp_ecp_0145\um
  - C:\mcp_ecp_0145\pkg
  - WORKING_CONTEXT.md
- 작업 전 상태:
  - EcoProtocol은 UE 5.7 C++ 프로젝트이며 프로젝트 루트에 Plugins 폴더가 없음
  - 실제 프로젝트 파일, 코드, 설정, 에셋은 수정하지 않는 1차 비침투 테스트로 승인됨
- 진행한 작업:
  - ChiR24/Unreal_mcp 저장소를 임시 폴더에 클론
  - npm ci 및 npm run build로 TypeScript MCP 서버 빌드 확인
  - npm run test:unit으로 단위 테스트 실행
  - UE 5.7 RunUAT BuildPlugin으로 McpAutomationBridge Win64 패키징 빌드 시도
  - 첫 BuildPlugin 시도는 긴 임시 경로로 인한 Windows 260자 경로 제한 문제 확인
  - 짧은 경로 C:\mcp_ecp_0145에서 BuildPlugin 재시도
- 수정된 내용:
  - WORKING_CONTEXT.md에 테스트 결과 기록 추가
  - EcoProtocol 프로젝트 코드, 설정, 에셋은 수정하지 않음
- 확인한 내용:
  - Git, Node, npm 사용 가능
  - EcoProtocol.uproject EngineAssociation은 5.7
  - Unreal_mcp package version은 0.5.21
  - TypeScript 빌드 성공
  - Vitest 단위 테스트 21개 파일, 222개 테스트 통과
  - npm audit에서 ip-address / express-rate-limit 관련 moderate 취약점 2건 확인
  - McpAutomationBridge는 UE 5.7에서 C++ 컴파일 중 McpAutomationBridge_TextureHandlers.cpp 286행 C4800 오류로 실패
  - 실패 원인은 FEditorFileUtils::PromptForCheckoutAndSave 반환값 EPromptReturnCode를 bool로 암시 변환한 코드로 확인됨
- 남은 문제:
  - 현재 ChiR24/Unreal_mcp main 커밋 870387b는 UE 5.7 Win64에서 그대로 패키징 성공하지 않음
  - 플러그인을 EcoProtocol에 바로 설치하는 것은 권장하지 않음
  - 임시 테스트 폴더 C:\mcp_ecp_0145 및 사용자 Temp 폴더에 테스트 산출물이 남아 있음
- 다음 작업 후보:
  - 사용자 허락 후 임시 클론에서 C4800 빌드 오류만 최소 패치하고 BuildPlugin 재검증
  - 또는 다른 Unreal MCP 후보를 같은 방식으로 비침투 테스트

## 수정사항 #0002
- 진행 시각: 2026-05-07 01:57:29 KST
- 작업자: AI
- 작업 목적: ChiR24 Unreal_mcp의 UE 5.7 C4800 컴파일 오류 최소 패치 검증 및 임시 산출물 정리
- 작업 대상:
  - C:\mcp_ecp_0145\um\plugins\McpAutomationBridge\Source\McpAutomationBridge\Private\McpAutomationBridge_TextureHandlers.cpp
  - C:\mcp_ecp_0145\pkg
  - C:\Users\jacob\AppData\Local\Temp\EcoProtocol_MCP_Test_20260507_014333
  - WORKING_CONTEXT.md
- 작업 전 상태:
  - McpAutomationBridge 플러그인은 UE 5.7 BuildPlugin 중 McpAutomationBridge_TextureHandlers.cpp 286행 C4800 오류로 실패
  - EcoProtocol 프로젝트에는 플러그인을 설치하지 않은 상태
- 진행한 작업:
  - 임시 클론에서 PromptForCheckoutAndSave 반환값을 FEditorFileUtils::EPromptReturnCode로 받은 뒤 PR_Success와 비교하도록 최소 수정
  - 기존 실패 패키징 산출물 C:\mcp_ecp_0145\pkg 삭제 후 BuildPlugin 재실행
  - UE 5.7 Win64 BuildPlugin 성공 여부 확인
  - 요청에 따라 임시 클론 및 패키징 산출물 삭제
- 수정된 내용:
  - 임시 클론의 McpAutomationBridge_TextureHandlers.cpp만 최소 패치
  - WORKING_CONTEXT.md에 검증 결과 기록 추가
  - EcoProtocol 프로젝트 코드, 설정, 에셋은 수정하지 않음
- 확인한 내용:
  - 패치 후 RunUAT BuildPlugin -TargetPlatforms=Win64 -Rocket 성공
  - 패키징 산출물에 UnrealEditor-McpAutomationBridge.dll 생성 확인
  - C:\mcp_ecp_0145 삭제 확인
  - C:\Users\jacob\AppData\Local\Temp\EcoProtocol_MCP_Test_20260507_014333 삭제 확인
  - 남은 node 프로세스 없음
- 남은 문제:
  - 패치는 임시 클론에서만 검증됐고 upstream 또는 EcoProtocol 프로젝트에는 적용되지 않음
  - EcoProtocol에 실제 설치하려면 플러그인 소스를 다시 가져와 동일 패치를 적용하거나 upstream 수정 여부를 확인해야 함
  - 설치 후 Unreal Editor 로드, MCP 연결, 읽기 전용 도구 동작은 아직 확인하지 않음
- 다음 작업 후보:
  - 사용자 허락 후 EcoProtocol에 패치된 McpAutomationBridge 플러그인을 설치하고 에디터 로드 테스트
  - 설치 전 별도 브랜치 또는 프로젝트 백업 전략 확정
  - MCP 연결은 우선 읽기 전용/status 도구만 검증

## 수정사항 #0003
- 진행 시각: 2026-05-07 02:05:13 KST
- 작업자: AI
- 작업 목적: 패치된 ChiR24 McpAutomationBridge 플러그인을 EcoProtocol 프로젝트에 적용하고 Editor 빌드 검증
- 작업 대상:
  - Plugins/McpAutomationBridge
  - Plugins/McpAutomationBridge/Source/McpAutomationBridge/Private/McpAutomationBridge_TextureHandlers.cpp
  - Binaries/Win64/EcoProtocolEditor.target
  - WORKING_CONTEXT.md
- 작업 전 상태:
  - EcoProtocol 프로젝트 루트에는 Plugins 폴더가 없었음
  - ChiR24 Unreal_mcp 원본은 UE 5.7에서 C4800 오류가 있어 최소 패치가 필요했음
  - Unreal Editor가 실행 중이고 Live Coding이 활성화되어 첫 빌드 검증이 막힘
- 진행한 작업:
  - ChiR24/Unreal_mcp를 짧은 임시 경로 C:\mcp_ecp_apply_015953에 클론
  - McpAutomationBridge_TextureHandlers.cpp에 UE 5.7 호환성 최소 패치 적용
  - 패치된 McpAutomationBridge 플러그인을 EcoProtocol/Plugins/McpAutomationBridge로 복사
  - EcoProtocolEditor Win64 Development 빌드 실행
  - Live Coding 활성화로 첫 빌드가 중단되어 사용자 허락 후 UnrealEditor.exe 프로세스 종료
  - EcoProtocolEditor Win64 Development 빌드 재실행
  - 임시 클론 C:\mcp_ecp_apply_015953 삭제
- 수정된 내용:
  - Plugins/McpAutomationBridge 신규 추가
  - McpAutomationBridge_TextureHandlers.cpp에서 PromptForCheckoutAndSave 반환값을 EPromptReturnCode로 명시 처리
  - 빌드 과정에서 Binaries/Win64/EcoProtocolEditor.target 갱신
  - EcoProtocol.uproject는 수정하지 않음
- 확인한 내용:
  - 패치가 프로젝트 복사본에 반영됨
  - UHT 처리 통과
  - EcoProtocolEditor Win64 Development 빌드 성공
  - Plugins/McpAutomationBridge/Binaries/Win64/UnrealEditor-McpAutomationBridge.dll 생성 확인
  - 임시 클론 C:\mcp_ecp_apply_015953 삭제 확인
  - 남은 UnrealEditor 또는 node 프로세스 없음
- 남은 문제:
  - Unreal Editor 실제 실행 후 플러그인 로드 상태는 아직 확인하지 않음
  - MCP 클라이언트 연결 및 읽기 전용 status 도구 동작은 아직 확인하지 않음
  - 플러그인 기본 설정상 loopback WebSocket 8090,8091을 사용하므로 포트 충돌 여부 확인 필요
  - MCP 권한이 크기 때문에 초기 연결 테스트는 status/read-only 도구로 제한 필요
- 다음 작업 후보:
  - Unreal Editor 실행 후 McpAutomationBridge 로드 로그 확인
  - MCP 클라이언트 설정 추가 전 포트와 인증 설정 검토
  - 읽기 전용 MCP status/tool-list 연결 테스트

## 수정사항 #0004
- 진행 시각: 2026-05-07 16:30:30 KST
- 작업자: AI
- 작업 목적: 음성 인식 기반 프로토타입의 1차 C++ 구조와 내장 마이크 볼륨 분석 기반 마련
- 작업 대상:
  - Source/EcoProtocol/EcoProtocol.Build.cs
  - Source/EcoProtocol/Voice
  - Source/EcoProtocol/Interactables
  - Source/EcoProtocol/AI
  - Source/EcoProtocol/Prototype
  - WORKING_CONTEXT.md
- 작업 전 상태:
  - 프로젝트에는 FirstPerson, Variant_Horror, Variant_Shooter 템플릿 코드가 있었지만 에코 프로토콜 전용 음성 입력, 키워드, 금기어, 음성 문, 소음 반응 엔티티 구조는 없었음
  - HTML 제안서와 docx 기획서상 핵심은 실제 마이크 입력, 데시벨 유사 볼륨 측정, STT 키워드/금기어/음성 암호 이벤트, 소음 반응 엔티티였음
  - 외부 STT 라이브러리 또는 모델 파일은 아직 사용자 승인을 받지 않았으므로 추가하지 않는 상태였음
- 진행한 작업:
  - UE 5.7 엔진의 AudioCaptureCore 및 Windows AudioCaptureWasapi 구현을 확인
  - EcoProtocol.Build.cs에 AudioCaptureCore 의존성과 Windows용 AudioCaptureWasapi 동적 로드 설정 추가
  - VoiceRecognitionSubsystem 추가: 마이크 장치 목록 조회, 마이크 캡처 시작/중지, RMS/Peak/dB 유사값 계산, 노이즈 플로어 보정, 볼륨 상태 판정, STT 결과 문자열 주입 및 키워드/명령/금기어 판정 이벤트 제공
  - VoiceInputComponent 추가: 플레이어 또는 액터에 붙여 마이크 캡처 시작, 보정 요청, 볼륨 상태 변화 및 큰 소음 이벤트를 Blueprint로 받을 수 있게 구성
  - VoiceEventComponent 추가: 데이터 에셋 등록과 키워드/음성 명령/금기어 이벤트를 Blueprint Implementable Event로 전달
  - VoiceKeywordDataAsset, VoiceCommandDataAsset, ForbiddenWordDataAsset 추가
  - VoiceLockedDoor 추가: 인식된 문자열 또는 VoiceCommandDataAsset 명령 ID로 열리는 테스트용 음성 암호 문
  - NoiseReactiveEntity 추가: 단일 플레이어 기준 마이크 볼륨 상태에 반응해 조사/추적/공격 상태로 전환하는 초기 소음 반응 엔티티
  - PrototypeObjectiveManager 추가: 아티팩트 회수, 탈출 성공, 실패 처리를 위한 최소 목표 관리자
- 수정된 내용:
  - Source/EcoProtocol/EcoProtocol.Build.cs에 AudioCaptureCore와 AudioCaptureWasapi 동적 로드 설정 추가
  - Source/EcoProtocol/Voice 아래 신규 C++ 파일 추가
  - Source/EcoProtocol/Interactables/VoiceLockedDoor.* 추가
  - Source/EcoProtocol/AI/NoiseReactiveEntity.* 추가
  - Source/EcoProtocol/Prototype/PrototypeObjectiveManager.* 추가
  - WORKING_CONTEXT.md에 이번 작업 기록 추가
- 확인한 내용:
  - 일반 Build.bat -NoHotReload 빌드는 Unreal Editor Live Coding 활성화 때문에 중단됨
  - UnrealHeaderTool은 신규 헤더 21개 처리를 통과함
  - Build.bat -LiveCoding EcoProtocolEditor Win64 Development 빌드에서 신규 C++ 파일 컴파일 성공
  - 외부 STT 라이브러리, 모델 파일, 클라우드 API, API Key는 추가하지 않음
- 남은 문제:
  - 실제 에디터 플레이에서 마이크 장치 권한, 입력 수치, 보정값, 볼륨 상태 변화는 아직 런타임 테스트 필요
  - STT 엔진은 아직 연동되지 않았고 SubmitRecognizedText를 통한 문자열 이벤트 경로만 준비됨
  - NoiseReactiveEntity는 단일 플레이어 위치를 소음 위치로 간주하는 초기 구현이며, 2인 협동/네트워크 소음 위치 동기화는 미구현
  - VoiceDebugWidget C++/UMG 구현은 아직 없음
  - 정식 비 Live Coding 빌드는 에디터 종료 또는 Live Coding 비활성화 후 재확인 필요
- 다음 작업 후보:
  - 에디터에서 VoiceInputComponent를 플레이어에 붙이고 마이크 입력/보정/상태 변화를 디버그 로그 또는 UMG로 확인
  - VoiceDebugWidget 추가
  - Whisper Tiny/Base 또는 Vosk 연동 방식 비교 후 사용자 승인 받고 STT 백엔드 구현
  - VoiceLockedDoor, NoiseReactiveEntity, PrototypeObjectiveManager를 테스트 맵에 배치해 짧은 루프 연결

## 수정사항 #0005
- 진행 시각: 2026-05-12 21:37:34 KST
- 작업자: AI
- 작업 목적: AI 개발 흐름 보강을 위해 andrej-karpathy-skills 저장소의 Codex 스킬 적용
- 작업 대상:
  - C:\Users\jacob\AppData\Local\JetBrains\Rider2025.3\aia\codex\skills\karpathy-guidelines
  - WORKING_CONTEXT.md
- 작업 전 상태:
  - 사용자 요청으로 https://github.com/forrestchang/andrej-karpathy-skills 저장소의 스킬을 프로젝트 작업 환경에 적용해야 했음
  - 원격 저장소 main 브랜치에는 skills/karpathy-guidelines/SKILL.md 하나가 확인됨
  - 로컬 Codex skills 경로에는 karpathy-guidelines 스킬이 아직 없었음
- 진행한 작업:
  - skill-installer 스킬의 설치 절차 확인
  - GitHub API와 raw 파일 조회로 원격 저장소의 SKILL.md 위치 및 스킬 메타데이터 확인
  - python 명령으로 설치 스크립트 실행을 시도했으나 WindowsApps python.exe 별칭 문제로 실패
  - py 런처로 install-skill-from-github.py를 실행하여 skills/karpathy-guidelines 설치
  - 설치 경로의 SKILL.md 존재 및 메타데이터 확인
- 수정된 내용:
  - C:\Users\jacob\AppData\Local\JetBrains\Rider2025.3\aia\codex\skills\karpathy-guidelines\SKILL.md 신규 설치
  - WORKING_CONTEXT.md에 이번 스킬 적용 기록 추가
- 확인한 내용:
  - 설치 대상 스킬 이름은 karpathy-guidelines
  - 스킬 설명은 코딩 작업 시 과한 복잡성, 불필요한 수정, 숨겨진 가정, 검증 기준 부재를 줄이기 위한 행동 지침임
  - 설치 스크립트는 py 런처로 성공했고, 설치된 SKILL.md가 확인됨
- 남은 문제:
  - 새 Codex 스킬은 현재 세션에 즉시 자동 로드되지 않을 수 있으므로 Codex 재시작 필요
  - 해당 스킬은 Unreal 프로젝트 파일이 아니라 Codex 사용자 환경에 설치됨
- 다음 작업 후보:
  - Codex 재시작 후 karpathy-guidelines 스킬이 사용 가능 목록에 나타나는지 확인
  - 이후 코드 작성/리뷰/리팩터링 작업에서 해당 스킬의 단순성, 국소 수정, 검증 기준 원칙 적용
