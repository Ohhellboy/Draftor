# SPDX-License-Identifier: Apache-2.0
"""Synthetic contributions for the isolated host and spare-card tests."""
from words import LIMIT

DEER = ("鹿邮", "lu you", "mine", 1)
LONG = ("鹿邮编辑部", "lu you bian ji bu", "mine", 1)
EIGHT = ("鹿邮编辑部测试组", "lu you bian ji bu ce shi zu", "mine", 1)
WEST = ("西鞍", "xi an", "mine", 1)
EDGE = [DEER, LONG, EIGHT, WEST, ("鹿邮", "lu you", "other", 1),
        ("路由", "lu you", "mine", 1), ("路由", "lu ren", "alt", 1)]


def size(rel, n):
    if not n:
        return []
    rows = [DEER]
    for a in "鸡纪机积击记基激即吉继集辑急济季几寄际技疾霁计肌祭":
        for b in "安岸鞍案暗按俺庵":
            if len(rows) >= n:
                return rows
            if not rel.locate(a+b)[2]:
                rows.append((a+b, "ji an", "lab", 1))
    raise RuntimeError(n)
