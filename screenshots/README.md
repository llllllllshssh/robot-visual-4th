# 运行截图存放位置

把虚拟机里实跑的截图按下面命名放本目录：

| 文件 | 对应验收用例 | 预期画面 |
|---|---|---|
| task1_pubsub.png | 任务1 | 发布方打印 num1/num2，订阅方打印 num1+num2 的和 |
| task2_success.png | 任务2 正常完成 | target=5，反馈 1→5，SUCCEEDED，final_count=5 |
| task2_reject.png | 任务2 非法目标 | target=0，服务端拒绝、客户端提示被拒绝 |
| task2_cancel.png | 任务2 进阶取消 | target=10，第 3 次反馈后取消，CANCELED，实际计数 |
