<img width="994" height="853" alt="image" src="https://github.com/user-attachments/assets/17bffd43-083c-4cd2-bad6-2b963a8f9844" />

<img width="1000" height="1059" alt="image" src="https://github.com/user-attachments/assets/e42efc86-a0c4-4f1c-9e0b-88335dc757b5" />
# bitmq · Protobuf 消息结构可视化

> 基于 `proto3` 的消息队列协议定义，包含 **2 个枚举（enum）** 与 **2 个消息体（message）**，用于消息序列化传输。

## 协议概览

| 项目 | 值 |
|:---|:---|
| syntax | `proto3` |
| package | `bitmq` |
| 枚举数量 | 2 |
| 消息数量 | 2 |

## 结构总览

```mermaid
classDiagram
    class Message {
        +Payload payload : 1
        +uint32 offset : 2
        +uint32 length : 3
    }
    class Payload {
        +BasicProperties properties : 1
        +string body : 2
        +string valid : 3
    }
    class BasicProperties {
        +string id : 1
        +DeliveryMode delivery_mode : 2
        +string routing_key : 3
    }
    Message *-- Payload : 包含
    Payload *-- BasicProperties : 包含
```

## 枚举定义

### ExchangeType · 交换机类型

| 编号 | 取值 | 含义 |
|:---:|:---|:---|
| 0 | `UNKNOWTYPE` | 未知类型（默认值） |
| 1 | `DIRECT` | 直连，精确匹配 routing_key |
| 2 | `FANOUT` | 扇形，广播给所有绑定队列 |
| 3 | `TOPIC` | 主题，通配符匹配 routing_key |

```mermaid
flowchart LR
    A[UNKNOWTYPE = 0<br/>未知类型] --> B[DIRECT = 1<br/>直连精确匹配]
    B --> C[FANOUT = 2<br/>扇形广播]
    C --> D[TOPIC = 3<br/>主题通配符]
```

### DeliveryMode · 持久化模式

| 编号 | 取值 | 含义 |
|:---:|:---|:---|
| 0 | `UNKNOWMODE` | 未知模式（默认值） |
| 1 | `UNDURABLE` | 非持久化，重启后丢失 |
| 2 | `DURABLE` | 持久化，落盘保存 |

```mermaid
flowchart LR
    A[UNKNOWMODE = 0<br/>未知模式] --> B[UNDURABLE = 1<br/>非持久化]
    B --> C[DURABLE = 2<br/>持久化落盘]
```

## 消息结构

### BasicProperties · 消息基础属性

| 编号 | 类型 | 字段 | 含义 |
|:---:|:---|:---|:---|
| 1 | `string` | `id` | 消息唯一 ID |
| 2 | `DeliveryMode` | `delivery_mode` | 引用枚举：持久化模式 |
| 3 | `string` | `routing_key` | 路由键，决定投递规则 |

### Message · 完整消息（嵌套结构）

| 编号 | 类型 | 字段 | 含义 |
|:---:|:---|:---|:---|
| 1 | `Payload` | `payload` | 消息载荷（嵌套） |
| 2 | `uint32` | `offset` | 队列/文件偏移量 |
| 3 | `uint32` | `length` | 消息字节长度 |

#### Message.Payload · 消息载荷

| 编号 | 类型 | 字段 | 含义 |
|:---:|:---|:---|:---|
| 1 | `BasicProperties` | `properties` | 基础属性（嵌套） |
| 2 | `string` | `body` | 消息正文 / 业务数据 |
| 3 | `string` | `valid` | 有效性标记 / 校验 |

## 层级包含关系

```mermaid
flowchart TD
    M[Message] --> P[Payload]
    P --> BP[BasicProperties]
    BP --> ID["id : string"]
    BP --> DM["delivery_mode : DeliveryMode 枚举"]
    BP --> RK["routing_key : string"]
    P --> BODY["body : string"]
    P --> VALID["valid : string"]
    M --> OFF["offset : uint32"]
    M --> LEN["length : uint32"]
```

```text
Message
├── payload (Payload)
│   ├── properties (BasicProperties)
│   │   ├── id            : string
│   │   ├── delivery_mode  : DeliveryMode 枚举
│   │   └── routing_key    : string
│   ├── body              : string
│   └── valid             : string
├── offset  : uint32
└── length  : uint32
```

## 设计要点

| 要点 | 说明 |
|:---|:---|
| **字段编号** | `1、2、3…` 是二进制序列化标识，上线后不可复用、不可改动，新增字段往后编号。 |
| **枚举 0 值** | proto3 要求每个枚举第一个取值为 0，作为字段未设置时的默认值。 |
| **嵌套消息** | `Payload` 定义在 `Message` 内部，作用域仅限 Message，结构划分更清晰。 |
| **uint32 用途** | 无符号 32 位整数，适合表示偏移量、长度等非负数值，序列化更省空间。 |

## Protobuf 原始定义

```protobuf
syntax = "proto3";
package bitmq;

enum ExchangeType {
    UNKNOWTYPE = 0;
    DIRECT = 1;
    FANOUT = 2;
    TOPIC = 3;
}

enum DeliveryMode {
    UNKNOWMODE = 0;
    UNDURABLE = 1;
    DURABLE = 2;
}

message BasicProperties {
    string id = 1;
    DeliveryMode delivery_mode = 2;
    string routing_key = 3;
}

message Message {
    message Payload {
        BasicProperties properties = 1;
        string body = 2;
        string valid = 3;
    }
    Payload payload = 1;
    uint32 offset = 2;
    uint32 length = 3;
}
```

> 图表基于 Mermaid 渲染，GitHub / GitLab / VS Code 预览均可直接显示。
