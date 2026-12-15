// 已恢复场景模块的共同帧；宿主只提供平台和实际游戏体两个边界。
#pragma once
#include "core/runtime/OuterSceneFrame.hpp"
#include "core/runtime/OuterSceneBindings.hpp"
#include "core/frontend/MenuPresentation.hpp"
#include "core/math/GameMath.hpp"
#include "core/frontend/MenuTitleReturn.hpp"
namespace kaikeidou {
struct OuterSceneHost {
 MenuScenePlatform& menu;PauseGameoverHost pause;
 EndingCreditsPlatform& ending;OuterSceneGameplayServices& gameplay;
};
class OuterSceneRuntime:private OuterSceneFrameServices {
 using U=std::uint32_t;using Q=std::uint64_t;
 GameStartEntryRefs game_;GameStartEntryGaps& gaps_;GameStartEntryReplayContext& replay_;GameStartEntryMachineFrame& frame_;
 MenuSceneRuntimeContext& context_;CollisionContext& collision_;EndingCreditsAssets& ending_;PauseGameoverContext& pause_;
 bool variant_,sealed_=false;unsigned precision_;GameMath& math_;OuterSceneHost host_;GameStartEntryMemory memory_;GameStartEntryMemoryExtensions extensions_;
 std::unique_ptr<PauseGameoverRuntime> pause_runtime_;std::size_t pause_allocations_count_=0;std::uint32_t pause_buffer_address_=0;
 PauseGameoverOutcome pause_outcome_;
 GameStartEntryMemory& view(){return memory_;}
 MenuScenePlatformResult invoke(const MenuSceneRequest& request){auto out=host_.menu.invoke(request);for(const auto& write:out.writes)view().write(write.address,write.bytes);frame_.registers.eax=out.eax;frame_.registers.ecx=out.ecx;frame_.registers.edx=out.edx;return out;}
 struct Front:MenuPresentationServices {
  OuterSceneRuntime& r;explicit Front(OuterSceneRuntime& owner):r(owner){}
  MenuScenePlatformResult api(MenuSceneApi a,std::vector<U> words={},std::vector<std::string_view> texts={}){return r.invoke({a,std::move(words),std::move(texts),{}});}
  std::int32_t input_count(U b)override{return static_cast<std::int32_t>(read_menu_scene_input(r.view(),b,r.variant_,[&](const MenuSceneRequest& q){return r.invoke(q);}));}
  U color(U a,U b,U c)override{return api(MenuSceneApi::color,{a,b,c}).eax;}void blend(U a,U b)override{api(MenuSceneApi::blend,{a,b});}
  void draw_font_text(std::int32_t x,std::int32_t y,std::string_view t,U ink,U font,U edge,U vertical)override{api(MenuSceneApi::draw_font_text,{U(x),U(y),ink,font,edge,vertical},{t});}
  void draw_rotated_sprite(U x,U y,Q z,Q a,U g,U t,U turn)override{api(MenuSceneApi::rotated_sprite,{x,y,U(z),U(z>>32),U(a),U(a>>32),g,t,turn});}
  void change_stage_resources(std::int32_t)override{THKKD_THROW(std::logic_error("Outer throttle unexpected resource dispatch"));}
  void present_component(MenuStartComponent)override{THKKD_THROW(std::logic_error("Outer throttle unexpected menu component"));}
  void draw_help(std::string_view,std::string_view)override{THKKD_THROW(std::logic_error("Outer throttle unexpected help"));}
  void move_cursor(U,U)override{THKKD_THROW(std::logic_error("Outer throttle unexpected cursor"));}void present_cursor()override{THKKD_THROW(std::logic_error("Outer throttle recursion"));}
  void brightness(U a,U b,U c)override{api(MenuSceneApi::brightness,{a,b,c});}void draw_graph(U x,U y,U g,U t)override{api(MenuSceneApi::draw_graph,{x,y,g,t});}
  U platform_random(U n)override{return api(MenuSceneApi::platform_random,{n}).eax;}U text_width(U f,std::string_view t)override{return api(MenuSceneApi::text_width_font,{f},{t}).eax;}
  MenuPresentationRegisters draw_formatted(U x,U y,U ink,std::string_view text,bool number,Q value)override{std::vector<U> words{x,y,ink};if(number){words.push_back(U(value));words.push_back(U(value>>32));}auto out=api(MenuSceneApi::draw_formatted,std::move(words),{text});return {out.eax,out.ecx};}
  U now_count(U n)override{return api(MenuSceneApi::now_count,{n}).eax;}void sleep_ms(U n)override{api(MenuSceneApi::sleep_ms,{n});}
  void menu_body(U)override{THKKD_THROW(std::logic_error("Outer throttle unexpected menu body"));}void replay_ui_route()override{THKKD_THROW(std::logic_error("Outer throttle unexpected Replay UI"));}
 }front_;
 struct Ending:EndingCreditsPlatform {
  OuterSceneRuntime& owner;explicit Ending(OuterSceneRuntime& r):owner(r){}
  EndingCreditsPlatformResult invoke(const EndingCreditsPlatformRequest& request)override{
   if(request.api==0x656c70){auto& r=owner.frame_.registers;const auto value=read_menu_scene_input(owner.view(),request.words.at(0),false,[&](const MenuSceneRequest& q){return owner.invoke(q);});r.eax=value;return {r.eax,r.ecx,r.edx,{}};}
   auto out=owner.host_.ending.invoke(request);auto& r=owner.frame_.registers;r.eax=out.eax;r.ecx=out.ecx;r.edx=out.edx;return out;
  }
  GameStartEntryMachineFrame& replay_input_frame(U caller,U binding)override{
   auto& frame=owner.frame_;auto& r=frame.registers;r.eax=binding;r.esp-=4;owner.view().word(r.esp,binding);r.esp-=4;owner.view().word(r.esp,caller+5u);return frame;
  }
  void observe_input_leaf(U caller,const GameStartEntryMachineFrame& frame,const MenuSceneInputLeafOutcome& out)override{
   owner.host_.ending.observe_input_leaf(caller,frame,out);
   if(out.kind==MenuSceneInputLeafKind::returned){auto& r=owner.frame_.registers;outer_scene_detail::add_flags(r,r.esp,4);r.esp+=4;}
  }
  void observe_text_copy(U destination,U source)override{owner.host_.ending.observe_text_copy(destination,source);}
 }ending_api_;
 MenuScenePlatformResult platform(const MenuSceneRequest& request)override{return host_.menu.invoke(request);}
 OuterSceneCallOutcome gameplay_body(GameStartEntryMachineFrame& f)override{return host_.gameplay.gameplay_body(view(),f);}
 OuterSceneCallOutcome replay_after_gameplay(GameStartEntryMachineFrame& f)override{return host_.gameplay.replay_after_gameplay(view(),f);}
 void throttle(GameStartEntryMachineFrame& f)override{f.registers.ecx=throttle_menu_frame(context_.timing,precision_,front_,&context_.keyboard_counts);}
 OuterSceneOutcome dispatch_scene(U scene,GameStartEntryMachineFrame& f)override{
  OuterSceneOutcome out;
  if(scene==100){
   const auto pause_scene=game_.pause.scene;
   if(pause_scene>6){
    pause_runtime_.reset();f.registers.eax=0;out.run_gameplay=true;return out;
   }
   if(pause_scene==0){
    const bool replay_eof=variant_&&(game_.pause.replay_cursor+1u==game_.pause.replay_count)&&((game_.pause.replay_mode&0xffu)==1u);
    const auto physical=replay_eof?1:host_.pause.overlay.physical_input_count(game_.pause.pause_binding);
    if(physical!=1){
     pause_runtime_.reset();f.registers.eax=0;out.run_gameplay=true;return out;
    }
   }
   if(!pause_runtime_||pause_allocations_count_!=replay_.allocations.size()||pause_buffer_address_!=replay_.buffer_address){
    pause_runtime_=std::make_unique<PauseGameoverRuntime>(game_,gaps_,replay_,context_.title,pause_,host_.pause,math_,precision_,variant_,extensions_);
    pause_allocations_count_=replay_.allocations.size();pause_buffer_address_=replay_.buffer_address;
   }
   pause_outcome_=pause_runtime_->update({f.registers.eax,f.registers.edi,0});pause_runtime_->memory().reconcile();view().reconcile();f.registers.eax=pause_outcome_.memory_fault?pause_outcome_.abi.eax:pause_outcome_.result;f.registers.edi=pause_outcome_.abi.edi;
   if(pause_outcome_.memory_fault){out.kind=OuterSceneOutcomeKind::memory_fault;out.source=pause_outcome_.abi.instruction;out.fault_address=pause_outcome_.fault_address;out.fault_bytes=pause_outcome_.fault_bytes;out.writing=pause_outcome_.writing;}else out.run_gameplay=pause_outcome_.result==0;
   if(out.run_gameplay)pause_runtime_.reset();
   return out;
  }
  view().reconcile();
  if(scene==101||scene==102){
   auto& r=f.registers;const U return_pc=scene==101?0x653453u:0x65345au;U pc=scene==101?0x65344eu:0x653455u;
#ifdef __EXCEPTIONS
   try{
#endif
    r.esp-=4;view().word(r.esp,return_pc);pc=scene==101?0x669dd0u:0x66c820u;r.esp-=4;view().word(r.esp,r.ebp);r.ebp=r.esp;const U locals=scene==101?0x1cu:0x28u;outer_scene_detail::compare_flags(r,r.esp,locals);r.esp-=locals;
    EndingCreditsRuntime ending(view(),game_,context_.title,ending_api_,variant_,precision_);if(scene==101)ending.ending();else ending.credits();
    pc=scene==101?0x66c5adu:0x66cd21u;r.esp=r.ebp;r.ebp=view().word(r.esp);r.esp+=4;pc=scene==101?0x66c5b0u:0x66cd24u;const auto target=view().word(r.esp);r.esp+=4;
    if(target!=return_pc){out.kind=OuterSceneOutcomeKind::transfer;out.source=pc;out.target=target;}
#ifdef __EXCEPTIONS
   }catch(const MenuSceneInputLeafOutcome& leaf){out.kind=OuterSceneOutcomeKind::input_transfer;out.source=leaf.source;out.target=leaf.target;out.fault_address=leaf.binding;}
   catch(const GameStartEntryAccessFault& fault){out.kind=OuterSceneOutcomeKind::memory_fault;out.source=pc;out.fault_address=fault.address;out.fault_bytes=fault.bytes;out.writing=fault.writing;}
#endif
   view().reconcile();
  }
  return out;
 }
public:
 OuterSceneRuntime(GameStartEntryRefs game,GameStartEntryGaps& gaps,GameStartEntryReplayContext& replay,GameStartEntryMachineFrame& frame,MenuSceneRuntimeContext& menu,
  CollisionContext& collision,EndingCreditsAssets& ending,GameAssets& assets,PauseGameoverContext& pause,
  bool replay_variant,unsigned precision,GameMath& math,OuterSceneHost host,const GameStartEntryMemoryExtensions& extra={}):
  game_(game),gaps_(gaps),replay_(replay),frame_(frame),context_(menu),collision_(collision),ending_(ending),pause_(pause),variant_(replay_variant),precision_(precision),math_(math),host_(host),memory_(game.random),front_(*this),ending_api_(*this){
   bind_game_start_entry(memory_,game_,gaps_,replay_,variant_);
   extensions_=outer_scene_extensions(game_,context_,collision_,ending_,assets,pause_,frame_,variant_,extra);
   for(const auto& item:extensions_) memory_.bind_bytes(item.address,item.data,item.size);
  }
 GameStartEntryMemory& memory(){return view();}
 void seal(){memory_.seal();sealed_=true;}
 OuterSceneOutcome step(){if(!sealed_)THKKD_THROW(std::logic_error("Seal outer scene initial state before stepping"));return step_outer_scene_frame(view(),frame_,*this,variant_);}
 const PauseGameoverOutcome& pause_outcome()const{return pause_outcome_;}
};
}
