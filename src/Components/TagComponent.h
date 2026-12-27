#pragma once

enum class Tag {
  None,
  Player,
  Enemy,
  Projectile,
  Obstacle,
  Npc,
  UIElement
};

struct TagComponent {
  Tag tag;

  TagComponent(Tag tag = Tag::None) : tag(tag) {}
};
