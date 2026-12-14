---
name: unreal-network-analysis
description: Debug Unreal multiplayer replication, RPC delivery, authority, ownership, relevancy and bandwidth using project code and local multiplayer captures.
---

# Multiplayer debugging

Scope this skill to project code, local test sessions and local Unreal captures. Identify the active replication system, server type, actor, owning connection, peers, level and scenario. Inspect the selected engine and project settings before assuming defaults.

## Trace a state change

- Start with an expected outcome per peer. Follow the authoritative write, replicated property registration, lifetime conditions, dirty marking where applicable, dormancy, relevancy, component or subobject registration and receiving OnRep logic. Check initial state versus later updates.
- For an RPC trace caller role, ownership at send time, direction, reliability, actor channel lifetime, serialization and receiving implementation. Check timing relative to possession, travel and destruction. Distinguish persistent state from a transient event. Check the late join case.
- Verify the actual replication backend before using backend-specific diagnostics. Compare local prediction, server correction and client presentation separately. A listen server exercising a local path can hide a remote-client defect.

## Validate

Reproduce with the smallest appropriate local setup. For delivery or ordering use a real server and remote client. A simulated net mode without a driver only tests branching. Check owner, observer and late join as appropriate. Use isolated test data and bounded scenarios.

For a supplied local Networking Insights capture first check that the relevant channels and connection are present. Select the correct direction, window and peer. Attribute packet content to objects, properties and RPCs. Distinguish frequency from payload size and bits from bytes. Compare like-for-like windows. Identify the measured path and a specific repeat test. If only source is available distinguish static findings from measured traffic.
