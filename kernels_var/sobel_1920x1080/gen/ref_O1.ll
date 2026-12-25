; ModuleID = 'kernels_var/sobel_1920x1080/ref.cpp'
source_filename = "kernels_var/sobel_1920x1080/ref.cpp"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

; Function Attrs: mustprogress nofree norecurse nosync nounwind memory(argmem: readwrite) uwtable
define dso_local void @_Z21sobel_codesign_filterPA1920_hS0_(ptr nocapture noundef readonly %input, ptr nocapture noundef writeonly %output) local_unnamed_addr #0 {
entry:
  br label %for.cond1.preheader

for.cond1.preheader:                              ; preds = %entry, %for.cond.cleanup3
  %indvars.iv135 = phi i64 [ 0, %entry ], [ %indvars.iv.next136, %for.cond.cleanup3 ]
  %cmp5 = icmp eq i64 %indvars.iv135, 0
  %cmp6 = icmp eq i64 %indvars.iv135, 1079
  %or.cond = or i1 %cmp5, %cmp6
  %arrayidx58.peel = getelementptr inbounds [1920 x i8], ptr %output, i64 %indvars.iv135, i64 0
  store i8 0, ptr %arrayidx58.peel, align 1, !tbaa !5
  %0 = add nuw nsw i64 %indvars.iv135, 1
  %1 = add nsw i64 %indvars.iv135, -1
  br label %for.body4

for.cond.cleanup:                                 ; preds = %for.cond.cleanup3
  ret void

for.cond.cleanup3:                                ; preds = %for.inc66
  %indvars.iv.next136 = add nuw nsw i64 %indvars.iv135, 1
  %exitcond138.not = icmp eq i64 %indvars.iv.next136, 1080
  br i1 %exitcond138.not, label %for.cond.cleanup, label %for.cond1.preheader, !llvm.loop !8

for.body4:                                        ; preds = %for.cond1.preheader, %for.inc66
  %indvars.iv = phi i64 [ 1, %for.cond1.preheader ], [ %indvars.iv.next, %for.inc66 ]
  %cmp10 = icmp eq i64 %indvars.iv, 1919
  %or.cond73 = or i1 %cmp10, %or.cond
  br i1 %or.cond73, label %for.inc66, label %for.cond17.preheader.preheader

for.cond17.preheader.preheader:                   ; preds = %for.body4
  %2 = add nsw i64 %indvars.iv, -1
  %arrayidx25.1 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %indvars.iv
  %3 = load i8, ptr %arrayidx25.1, align 1, !tbaa !5
  %conv.1 = zext i8 %3 to i32
  %mul40.1 = mul nsw i32 %conv.1, -2
  %arrayidx25 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %2
  %4 = load i8, ptr %arrayidx25, align 1, !tbaa !5
  %conv = zext i8 %4 to i32
  %5 = add nuw nsw i64 %indvars.iv, 1
  %arrayidx25.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %5
  %6 = load i8, ptr %arrayidx25.2, align 1, !tbaa !5
  %conv.2 = zext i8 %6 to i32
  %7 = add nuw nsw i32 %conv, %conv.2
  %add41.2 = sub nsw i32 %mul40.1, %7
  %8 = add nuw nsw i64 %indvars.iv, 1
  %arrayidx25.2.1 = getelementptr inbounds [1920 x i8], ptr %input, i64 %indvars.iv135, i64 %8
  %9 = load i8, ptr %arrayidx25.2.1, align 1, !tbaa !5
  %conv.2.1 = zext i8 %9 to i32
  %mul.2.1 = shl nuw nsw i32 %conv.2.1, 1
  %arrayidx25.1118 = getelementptr inbounds [1920 x i8], ptr %input, i64 %indvars.iv135, i64 %2
  %10 = load i8, ptr %arrayidx25.1118, align 1, !tbaa !5
  %conv.1121 = zext i8 %10 to i32
  %11 = shl nuw nsw i32 %conv.1121, 1
  %12 = add nuw nsw i32 %11, %conv
  %arrayidx25.2126 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %2
  %13 = load i8, ptr %arrayidx25.2126, align 1, !tbaa !5
  %conv.2129 = zext i8 %13 to i32
  %14 = add nuw nsw i32 %mul.2.1, %conv.2
  %15 = add nuw nsw i32 %12, %conv.2129
  %add38.2131 = sub nsw i32 %14, %15
  %add41.2133 = add nsw i32 %add41.2, %conv.2129
  %arrayidx25.1.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %indvars.iv
  %16 = load i8, ptr %arrayidx25.1.2, align 1, !tbaa !5
  %conv.1.2 = zext i8 %16 to i32
  %mul40.1.2 = shl nuw nsw i32 %conv.1.2, 1
  %add41.1.2 = add nsw i32 %mul40.1.2, %add41.2133
  %17 = add nuw nsw i64 %indvars.iv, 1
  %arrayidx25.2.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %17
  %18 = load i8, ptr %arrayidx25.2.2, align 1, !tbaa !5
  %conv.2.2 = zext i8 %18 to i32
  %add38.2.2 = add nsw i32 %add38.2131, %conv.2.2
  %add41.2.2 = add nsw i32 %add41.1.2, %conv.2.2
  %cond = tail call i32 @llvm.abs.i32(i32 %add38.2.2, i1 true)
  %cond51 = tail call i32 @llvm.abs.i32(i32 %add41.2.2, i1 true)
  %add52 = add nuw nsw i32 %cond, %cond51
  %spec.select139 = tail call i32 @llvm.umin.i32(i32 %add52, i32 255)
  %spec.select = trunc i32 %spec.select139 to i8
  br label %for.inc66

for.inc66:                                        ; preds = %for.cond17.preheader.preheader, %for.body4
  %.sink = phi i8 [ 0, %for.body4 ], [ %spec.select, %for.cond17.preheader.preheader ]
  %arrayidx58 = getelementptr inbounds [1920 x i8], ptr %output, i64 %indvars.iv135, i64 %indvars.iv
  store i8 %.sink, ptr %arrayidx58, align 1, !tbaa !5
  %indvars.iv.next = add nuw nsw i64 %indvars.iv, 1
  %exitcond.not = icmp eq i64 %indvars.iv.next, 1920
  br i1 %exitcond.not, label %for.cond.cleanup3, label %for.body4, !llvm.loop !10
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare i32 @llvm.abs.i32(i32, i1 immarg) #1

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare i32 @llvm.umin.i32(i32, i32) #1

attributes #0 = { mustprogress nofree norecurse nosync nounwind memory(argmem: readwrite) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{!"Ubuntu clang version 18.1.3 (1ubuntu1)"}
!5 = !{!6, !6, i64 0}
!6 = !{!"omnipotent char", !7, i64 0}
!7 = !{!"Simple C++ TBAA"}
!8 = distinct !{!8, !9}
!9 = !{!"llvm.loop.mustprogress"}
!10 = distinct !{!10, !9, !11}
!11 = !{!"llvm.loop.peeled.count", i32 1}
