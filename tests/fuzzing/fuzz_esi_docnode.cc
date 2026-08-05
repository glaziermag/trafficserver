/** @file

  Fuzz target for EsiLib::DocNodeList::unpack(), the packed-ESI deserializer.

  Licensed to the Apache Software Foundation (ASF) under one or more contributor license
  agreements.  See the NOTICE file distributed with this work for additional information regarding
  copyright ownership.  The ASF licenses this file to you under the Apache License, Version 2.0
  (the "License"); you may not use this file except in compliance with the License.  You may obtain
  a copy of the License at

      http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software distributed under the License
  is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express
  or implied. See the License for the specific language governing permissions and limitations under
  the License.
 */

#include <cstddef>
#include <cstdint>
#include <string>

#include "DocNode.h"

// Unlike fuzz_esi.cc this drives only the packed-node deserializer, not EsiParser,
// so it does not need the ESI parser's TS API surface.
extern "C" int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  if (size == 0 || size > 65536) {
    return 0;
  }

  EsiLib::DocNodeList node_list;
  node_list.unpack(std::string(reinterpret_cast<const char *>(data), size));

  return 0;
}
