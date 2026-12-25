; ModuleID = 'kernels_var/gauss_1920x1080/gen/ref_pre.ll'
source_filename = "kernels_var/gauss_1920x1080/ref.cpp"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-pc-linux-gnu"

; Function Attrs: mustprogress nofree norecurse nosync nounwind memory(argmem: readwrite) uwtable
define dso_local void @_Z12gauss_filterPA1920_hS0_(ptr nocapture noundef readonly %input, ptr nocapture noundef writeonly %output) local_unnamed_addr #0 {
entry:
  %hw_result = alloca i8, align 1
  br label %for.cond1.preheader, !hwsw.partition !5

for.cond1.preheader:                              ; preds = %for.cond.cleanup3, %entry
  %indvars.iv91 = phi i64 [ 0, %entry ], [ %0, %for.cond.cleanup3 ], !hwsw.partition !5
  %cmp5 = icmp eq i64 %indvars.iv91, 0, !hwsw.partition !5
  %cmp6 = icmp eq i64 %indvars.iv91, 1079, !hwsw.partition !5
  %or.cond = or i1 %cmp5, %cmp6, !hwsw.partition !5
  %arrayidx12.peel = getelementptr inbounds [1920 x i8], ptr %output, i64 %indvars.iv91, i64 0, !hwsw.partition !5
  store i8 0, ptr %arrayidx12.peel, align 1, !tbaa !6, !hwsw.partition !5
  %0 = add nuw nsw i64 %indvars.iv91, 1, !hwsw.partition !5
  %1 = add nsw i64 %indvars.iv91, -1, !hwsw.partition !5
  br label %for.body4, !hwsw.partition !5

for.cond.cleanup:                                 ; preds = %for.cond.cleanup3
  ret void, !hwsw.partition !5

for.cond.cleanup3:                                ; preds = %for.inc41
  %exitcond94.not = icmp eq i64 %0, 1080, !hwsw.partition !5
  br i1 %exitcond94.not, label %for.cond.cleanup, label %for.cond1.preheader, !llvm.loop !9, !hwsw.partition !5

for.body4:                                        ; preds = %for.inc41, %for.cond1.preheader
  %indvars.iv = phi i64 [ 1, %for.cond1.preheader ], [ %indvars.iv.next, %for.inc41 ], !hwsw.partition !5
  %cmp10 = icmp eq i64 %indvars.iv, 1919, !hwsw.partition !5
  %or.cond48 = or i1 %cmp10, %or.cond, !hwsw.partition !5
  br i1 %or.cond48, label %for.inc41, label %for.cond17.preheader.preheader, !hwsw.partition !5

for.cond17.preheader.preheader:                   ; preds = %for.body4
  %2 = add nsw i64 %indvars.iv, -1, !hwsw.partition !5
  %3 = add nuw nsw i64 %indvars.iv, 1, !hwsw.partition !5
  %arrayidx25.2.1 = getelementptr inbounds [1920 x i8], ptr %input, i64 %indvars.iv91, i64 %3, !hwsw.partition !5
  %4 = load i8, ptr %arrayidx25.2.1, align 1, !tbaa !6, !hwsw.partition !11
  %conv.2.1 = zext i8 %4 to i32, !hwsw.partition !12
  %mul.2.1 = shl nuw nsw i32 %conv.2.1, 1, !hwsw.partition !12
  %arrayidx25.1.1 = getelementptr inbounds [1920 x i8], ptr %input, i64 %indvars.iv91, i64 %indvars.iv, !hwsw.partition !5
  %5 = load i8, ptr %arrayidx25.1.1, align 1, !tbaa !6, !hwsw.partition !11
  %conv.1.1 = zext i8 %5 to i32, !hwsw.partition !12
  %mul.1.1 = shl nuw nsw i32 %conv.1.1, 2, !hwsw.partition !12
  %arrayidx25.179 = getelementptr inbounds [1920 x i8], ptr %input, i64 %indvars.iv91, i64 %2, !hwsw.partition !5
  %6 = load i8, ptr %arrayidx25.179, align 1, !tbaa !6, !hwsw.partition !11
  %conv.180 = zext i8 %6 to i32, !hwsw.partition !12
  %mul.182 = shl nuw nsw i32 %conv.180, 1, !hwsw.partition !12
  %arrayidx25.1 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %indvars.iv, !hwsw.partition !5
  %7 = load i8, ptr %arrayidx25.1, align 1, !tbaa !6, !hwsw.partition !11
  %conv.1 = zext i8 %7 to i32, !hwsw.partition !12
  %mul.1 = shl nuw nsw i32 %conv.1, 1, !hwsw.partition !12
  %arrayidx25 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %2, !hwsw.partition !5
  %8 = load i8, ptr %arrayidx25, align 1, !tbaa !6, !hwsw.partition !11
  %conv = zext i8 %8 to i32, !hwsw.partition !12
  %add32.1 = add nuw nsw i32 %mul.1, %conv, !hwsw.partition !12
  %arrayidx25.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %1, i64 %3, !hwsw.partition !5
  %9 = load i8, ptr %arrayidx25.2, align 1, !tbaa !6, !hwsw.partition !11
  %conv.2 = zext i8 %9 to i32, !hwsw.partition !12
  %add32.2 = add nuw nsw i32 %add32.1, %conv.2, !hwsw.partition !12
  %add32.183 = add nuw nsw i32 %mul.182, %add32.2, !hwsw.partition !12
  %add32.1.1 = add nuw nsw i32 %mul.1.1, %add32.183, !hwsw.partition !12
  %add32.2.1 = add nuw nsw i32 %mul.2.1, %add32.1.1, !hwsw.partition !12
  %arrayidx25.284 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %2, !hwsw.partition !5
  %10 = load i8, ptr %arrayidx25.284, align 1, !tbaa !6, !hwsw.partition !11
  %conv.285 = zext i8 %10 to i32, !hwsw.partition !12
  %add32.288 = add nuw nsw i32 %add32.2.1, %conv.285, !hwsw.partition !12
  %arrayidx25.1.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %indvars.iv, !hwsw.partition !5
  %11 = load i8, ptr %arrayidx25.1.2, align 1, !tbaa !6, !hwsw.partition !11
  %conv.1.2 = zext i8 %11 to i32, !hwsw.partition !12
  %mul.1.2 = shl nuw nsw i32 %conv.1.2, 1, !hwsw.partition !12
  %add32.1.2 = add nuw nsw i32 %mul.1.2, %add32.288, !hwsw.partition !12
  %arrayidx25.2.2 = getelementptr inbounds [1920 x i8], ptr %input, i64 %0, i64 %3, !hwsw.partition !5
  %12 = load i8, ptr %arrayidx25.2.2, align 1, !tbaa !6, !hwsw.partition !11
  %conv.2.2 = zext i8 %12 to i32, !hwsw.partition !12
  %add32.2.2 = add nuw nsw i32 %add32.1.2, %conv.2.2, !hwsw.partition !12
  %shr = lshr i32 %add32.2.2, 4, !hwsw.partition !12
  call void @gauss_hw_gen_c(i8 %8, i8 %7, i8 %9, i8 %6, i8 %5, i8 %4, i8 %10, i8 %11, i8 %12, ptr %hw_result), !hwsw.partition !13
  %hw_value = load i8, ptr %hw_result, align 1
  %conv36 = trunc i32 %shr to i8, !hwsw.partition !12
  br label %for.inc41, !hwsw.partition !5

for.inc41:                                        ; preds = %for.cond17.preheader.preheader, %for.body4
  %.sink = phi i8 [ %hw_value, %for.cond17.preheader.preheader ], [ 0, %for.body4 ], !hwsw.partition !5
  %arrayidx12 = getelementptr inbounds [1920 x i8], ptr %output, i64 %indvars.iv91, i64 %indvars.iv, !hwsw.partition !5
  store i8 %.sink, ptr %arrayidx12, align 1, !tbaa !6, !hwsw.partition !5
  %indvars.iv.next = add nuw nsw i64 %indvars.iv, 1, !hwsw.partition !5
  %exitcond.not = icmp eq i64 %indvars.iv.next, 1920, !hwsw.partition !5
  br i1 %exitcond.not, label %for.cond.cleanup3, label %for.body4, !llvm.loop !14, !hwsw.partition !5
}

declare void @gauss_hw_gen_c(i8, i8, i8, i8, i8, i8, i8, i8, i8, ptr)

attributes #0 = { mustprogress nofree norecurse nosync nounwind memory(argmem: readwrite) uwtable "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.module.flags = !{!0, !1, !2, !3}
!llvm.ident = !{!4}

!0 = !{i32 1, !"wchar_size", i32 4}
!1 = !{i32 8, !"PIC Level", i32 2}
!2 = !{i32 7, !"PIE Level", i32 2}
!3 = !{i32 7, !"uwtable", i32 2}
!4 = !{!"Ubuntu clang version 18.1.3 (1ubuntu1)"}
!5 = !{!"software"}
!6 = !{!7, !7, i64 0}
!7 = !{!"omnipotent char", !8, i64 0}
!8 = !{!"Simple C++ TBAA"}
!9 = distinct !{!9, !10}
!10 = !{!"llvm.loop.mustprogress"}
!11 = !{!"boundary"}
!12 = !{!"hardware"}
!13 = !{!"hw_invocation"}
!14 = distinct !{!14, !10, !15}
!15 = !{!"llvm.loop.peeled.count", i32 1}
